// Emscripten 7.0.1 can emit the legacy GL matrix initializer before
// GLImmediate is declared when the emulation libraries form a dependency cycle.
// Move only that eager initializer into GLImmediate's existing postset, which
// runs after the library objects have been declared. Keep SDK setup hooks intact.
// https://github.com/emscripten-core/emscripten/blob/main/src/lib/libglemu.js
(() => {
    const library = LibraryManager.library;
    const dependencies = library.$GLImmediateSetup__deps;
    if (!Array.isArray(dependencies)) return;
    const eager = dependencies.filter(dependency => typeof dependency === 'function' &&
        String(dependency).includes('GLImmediate.matrixLib'));
    if (!eager.length) return;
    addToLibrary({
        $GLImmediateSetup__deps: dependencies.filter(dependency => !eager.includes(dependency)),
        $GLImmediate__postset: eager.map(initialize => initialize()).join('\n') + '\n' +
            (library.$GLImmediate__postset || ''),
    });
})();
