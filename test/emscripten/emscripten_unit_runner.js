// Browser harness for the Emscripten unit specs.
(function() {
    "use strict";

    var specs = window.PDG_UNIT_SPECS.web.slice();
    // Select focused shared specs without loading unrelated platform suites.
    var selectedSpecs = new URLSearchParams(window.location.search).get("specs");
    if (selectedSpecs) {
        var requested = selectedSpecs.split(",");
        if (requested.some(function(name) { return specs.indexOf(name) === -1; }))
            throw new Error("Unknown unit spec selection: " + selectedSpecs);
        specs = requested;
    }
    var moduleCache = {};
    var loadErrors = [];
    var specFailures = [];
    var executedSpecs = 0;
    var cacheToken = Date.now().toString(36);
    var statusNode = document.getElementById("pdg-test-status");
    var loadErrorNode = document.getElementById("pdg-load-errors");

    function setStatus(message) {
        statusNode.textContent = message;
    }

    function requestSource(url) {
        var request = new XMLHttpRequest();
        request.open("GET", url + (url.indexOf("?") === -1 ? "?" : "&") +
            "_pdg_cache=" + cacheToken, false);
        request.send(null);
        if ((request.status >= 200 && request.status < 300) || request.status === 0) {
            return request.responseText;
        }
        return null;
    }

    function resolveSource(request, parentUrl) {
        var resolved = new URL(request, parentUrl).href;
        var candidates = /\.[^/]+$/.test(new URL(resolved).pathname)
            ? [resolved]
            : [resolved + ".js", resolved.replace(/\/$/, "") + "/index.js"];
        for (var i = 0; i < candidates.length; i++) {
            var source = requestSource(candidates[i]);
            if (source !== null) return { url: candidates[i], source: source };
        }
        throw new Error("Cannot load module " + request + " from " + parentUrl);
    }

    var pathModule = {
        join: function() {
            return Array.prototype.join.call(arguments, "/").replace(/\/+/g, "/");
        },
        resolve: function(value) { return value || "."; },
        dirname: function(value) { return value.replace(/\/[^/]*$/, "") || "."; },
        basename: function(value) { return value.split("/").pop(); }
    };

    function browserRequire(request, parentUrl) {
        if (request === "pdg") return window.pdg;
        if (request === "fs") {
            return {
                readdirSync: function(path) { return window.FS.readdir(path); },
                readFileSync: function(path, options) {
                    var encoding = typeof options === "string" ? options : options && options.encoding;
                    if (encoding) return window.FS.readFile(path, { encoding: encoding });
                    var bytes = window.FS.readFile(path);
                    bytes.toString = function(requestedEncoding) {
                        return new TextDecoder(requestedEncoding || "utf-8").decode(bytes);
                    };
                    return bytes;
                },
                writeFileSync: function(path, data) { return window.FS.writeFile(path, data); },
                unlinkSync: function(path) { return window.FS.unlink(path); },
                existsSync: function(path) {
                    try { window.FS.stat(path); return true; } catch (error) { return false; }
                }
            };
        }
        if (request === "path") return pathModule;
        if (request === "os") return { tmpdir: function() { return "/tmp"; } };
        if (request.charAt(0) !== "." && request.charAt(0) !== "/") {
            return window.require(request);
        }

        var loaded = resolveSource(request, parentUrl);
        if (moduleCache[loaded.url]) return moduleCache[loaded.url].exports;

        var module = { exports: {} };
        moduleCache[loaded.url] = module;
        var localRequire = function(name) { return browserRequire(name, loaded.url); };
        var dirname = loaded.url.replace(/\/[^/]*$/, "");
        try {
            var factory = new Function("require", "module", "exports", "__filename", "__dirname",
                loaded.source + "\n//# sourceURL=" + loaded.url);
            factory(localRequire, module, module.exports, loaded.url, dirname);
        } catch (error) {
            delete moduleCache[loaded.url];
            throw error;
        }
        return module.exports;
    }

    function recordLoadError(name, error) {
        var message = name + ": " + (error && error.stack ? error.stack : error);
        loadErrors.push(message);
        var item = document.createElement("li");
        item.textContent = message;
        loadErrorNode.appendChild(item);
        console.error("[PDG TEST LOAD ERROR] " + message);
    }

    function finish(runner) {
        var results = runner.results();
        var failed = results.failedCount + loadErrors.length;
        var result = {
            status: failed === 0 ? "passed" : "failed",
            specs: executedSpecs,
            assertions: results.totalCount,
            jasmineFailures: results.failedCount,
            loadFailures: loadErrors.length,
            loadErrors: loadErrors.map(function(message) { return message.split("\n")[0]; }),
            failureDetails: specFailures,
            loadedFiles: specs.length + 1
        };
        if (window.pdgTypeScriptInventory) result.typescriptInventory = window.pdgTypeScriptInventory;
        window.pdgTestResults = result;
        document.documentElement.setAttribute("data-status", result.status);
        document.getElementById("pdg-result-json").textContent = JSON.stringify(result);
        setStatus(result.status.toUpperCase() + ": " + result.specs + " specs, " + failed + " failures");
        document.title = "PDG UNIT TESTS: " + result.status.toUpperCase();
        if (window.pdg && typeof window.pdg.quit === "function") window.pdg.quit();
    }

    function loadHelper(base) {
        var helper = resolveSource("spec/SpecHelper.js", base);
        var module = { exports: {} };
        moduleCache[helper.url] = module;
        var helperFactory = new Function("require", "module", "exports", "__filename", "__dirname",
            helper.source + "\n//# sourceURL=" + helper.url);
        helperFactory(function(name) { return browserRequire(name, helper.url); }, module, module.exports,
            helper.url, helper.url.replace(/\/[^/]*$/, ""));
    }

    function runSpecs() {
        if (new URLSearchParams(window.location.search).get("mvc") === "typescript")
            window.process.env.PDG_MVC_MODULE = "../../build/typescript/mvc-app";
        var base = window.location.href;
        browserRequire("./lib/jasmine_async.js", base)(window);
        setStatus("Loading SpecHelper and " + specs.length + " spec files...");
        try {
            loadHelper(base);
        } catch (error) {
            recordLoadError("SpecHelper.js", error);
        }

        specs.forEach(function(name) {
            try {
                browserRequire("./spec/" + name + ".spec.js", base);
            } catch (error) {
                recordLoadError(name + ".spec.js", error);
            }
        });

        var jasmineEnv = jasmine.getEnv();
        var htmlReporter = new jasmine.HtmlReporter(document);
        jasmineEnv.updateInterval = 250;
        jasmineEnv.addReporter(htmlReporter);
        jasmineEnv.addReporter({
            reportSpecStarting: function(spec) {
                console.log("[PDG TEST START] " + spec.getFullName());
            },
            reportSpecResults: function(spec) {
                var results = spec.results();
                if (!results.skipped) ++executedSpecs;
                console.log("[PDG TEST " + (results.passed() ? "PASS" : "FAIL") + "] " + spec.getFullName());
                if (!results.passed()) {
                    results.getItems().forEach(function(item) {
                        if (item && item.passed && !item.passed()) {
                            var trace = item.trace && item.trace.stack ? "\n" + item.trace.stack : "";
                            var detail = spec.getFullName() + ": " + (item.message || item.trace || item) + trace;
                            specFailures.push(detail);
                            console.error("[PDG TEST DETAIL] " + detail);
                            var node = document.createElement("li");
                            node.textContent = detail;
                            loadErrorNode.appendChild(node);
                        }
                    });
                }
            }
        });
        jasmineEnv.addReporter({ reportRunnerResults: finish });
        jasmineEnv.specFilter = function(spec) { return htmlReporter.specFilter(spec); };
        setStatus("Running unit specs...");
        jasmineEnv.execute();
    }

    function failInitialization(message) {
        recordLoadError("libpdg.js", new Error(message));
        var result = { status: "failed", specs: 0, jasmineFailures: 0, loadFailures: loadErrors.length };
        window.pdgTestResults = result;
        document.documentElement.setAttribute("data-status", "failed");
        document.getElementById("pdg-result-json").textContent = JSON.stringify(result);
        setStatus("FAIL: " + message);
        document.title = "PDG UNIT TESTS: FAILED";
    }

    function waitForPdg(deadline) {
        if (window.pdg && window.pdg.pdgReady) {
            runSpecs();
        } else if (Date.now() > deadline) {
            failInitialization("initialization timed out");
        } else {
            setTimeout(function() { waitForPdg(deadline); }, 25);
        }
    }

    function start() {
        if (window.location.protocol === "file:") {
            failInitialization("serve this directory over HTTP; browsers block Wasm from file:// URLs");
            return;
        }
        var script = document.createElement("script");
        script.src = "../build/wasm/wasm32/libpdg.js?_pdg_cache=" + cacheToken;
        script.onerror = function() { failInitialization("libpdg.js failed to load"); };
        document.head.appendChild(script);
        waitForPdg(Date.now() + 30000);
    }

    start();
})();
