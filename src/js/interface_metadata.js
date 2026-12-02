'use strict';

// Structured introspection reads declarations and export descriptors, never
// constructors, instance methods, or accessors. Queries return independent data.
var own = Object.prototype.hasOwnProperty;
function clone(value) { return JSON.parse(JSON.stringify(value)); }

// Project source contracts onto a captured runtime. Unavailable classes cannot
// leak through optional arguments or event payloads into a headless consumer.
function project(api) {
    var classes = Object.create(null);
    api.interface.forEach(function(item) { if (item.type === 'class') classes[item.name] = true; });
    var schemas = api.schemas || {}, invalid = Object.create(null), unavailable = [];
    function supported(value) {
        if (!value || typeof value !== 'object') return true;
        if (value.variants) {
            var variant = value.variants.filter(function(item) { return item.runtimes.indexOf(api.runtime_profile.runtime) >= 0; })[0];
            return !!variant && supported(variant);
        }
        if (value.schema && invalid[value.schema]) return false;
        if (invalid[value.type] || invalid[value.returns]) return false;
        function typed(contract) {
            return contract && ['schema','type','builtin','items','values','one_of','variants','promise','literal'].some(function(key) { return own.call(contract,key); });
        }
        var match = /^object (\w+)$/.exec(value.type || '');
        if (match && !typed(value.contract || value.value_contract) && (!classes[match[1]] && !schemas[match[1]] || invalid[match[1]])) return false;
        match = /^object (\w+)$/.exec(value.returns || '');
        if (match && !typed(value.returns_contract) && (!classes[match[1]] && !schemas[match[1]] || invalid[match[1]])) return false;
        return Object.keys(value).every(function(key) {
            return key === 'variants' || supported(value[key]);
        });
    }
    var changed;
    do {
        changed = false;
        Object.keys(schemas).forEach(function(name) {
            if (invalid[name] || schemas[name].kind === 'event_map') return;
            if (!supported(schemas[name])) { invalid[name] = true; changed = true; }
        });
    } while (changed);
    Object.keys(schemas).forEach(function(name) {
        if (schemas[name].kind !== 'event_map') return;
        Object.keys(schemas[name].entries).forEach(function(key) {
            if (!supported(schemas[name].entries[key])) delete schemas[name].entries[key];
        });
    });
    function members(items, owner) {
        return items.filter(function(item) {
            if (item.interface) { item.interface = members(item.interface, item.name); return true; }
            if (item.params) {
                var overloaded = Array.isArray(item.params[0]);
                var variants = overloaded ? item.params : [item.params];
                variants = variants.map(function(params) {
                    params = params.slice();
                    while (params.length && params[params.length - 1].optional && !supported(params[params.length - 1])) params.pop();
                    return params;
                }).filter(supported);
                if (variants.length) item.params = overloaded ? variants : variants[0];
                else { unavailable.push(owner + '.' + item.name); return false; }
            }
            if (!supported(item)) { unavailable.push(owner + '.' + item.name); return false; }
            return true;
        });
    }
    api.interface = members(api.interface, api.name);
    // Only reachable schemas impose dependencies (in particular @types/node).
    var used = Object.create(null);
    function visit(value) {
        if (!value || typeof value !== 'object') return;
        if (value.variants) {
            value.variants.filter(function(v) { return v.runtimes.indexOf(api.runtime_profile.runtime) >= 0; }).forEach(visit);
            return;
        }
        var names = [];
        if (value.schema) names.push(value.schema);
        if (schemas[value.type]) names.push(value.type);
        if (schemas[value.returns]) names.push(value.returns);
        [value.type, value.returns].forEach(function(type) {
            var match = /^object (\w+)$/.exec(type || '');
            if (match && schemas[match[1]]) names.push(match[1]);
        });
        if (value.extends) names = names.concat(value.extends);
        names.forEach(function(name) {
            if (!schemas[name] || used[name]) return;
            used[name] = true; visit(schemas[name]);
        });
        Object.keys(value).forEach(function(key) { visit(value[key]); });
    }
    visit(api.interface);
    Object.keys(schemas).forEach(function(name) { if (!used[name]) delete schemas[name]; });
    api.unavailable_members = unavailable.sort();
    return api;
}

function install(exports, declarations, runtimeProfile) {
    function inventory() {
        var api = clone(declarations);
        if (runtimeProfile) api.runtime_profile = clone(runtimeProfile);
        api.interface = api.interface.filter(function(member) {
            return !member.internal && own.call(exports, member.name) &&
                (!member.runtimes || !runtimeProfile || member.runtimes.indexOf(runtimeProfile.runtime) >= 0);
        });
        if (api.contract_coverage) {
            var applied = [], unavailable = api.contract_coverage.unavailable.slice();
            api.contract_coverage.applied.forEach(function(name) {
                (name.split('.')[0] === api.name || own.call(exports, name.split('.')[0]) ? applied : unavailable).push(name);
            });
            api.contract_coverage.applied = applied;
            api.contract_coverage.unavailable = unavailable;
        }
        api.interface.forEach(function(member) {
            if (member.interface) member.interface = member.interface.filter(function(item) {
                if (item.internal) return false;
                // Native members are installed on prototypes (including inherited
                // descriptors), or on the constructor for static members. Never
                // read a property value: native getters may require a live owner.
                if (item.type === 'constructor') return true;
                var exported = Object.getOwnPropertyDescriptor(exports, member.name);
                var constructor = exported && exported.value;
                var prototype = constructor && Object.getOwnPropertyDescriptor(constructor, 'prototype');
                var target = item.static ? constructor : prototype && prototype.value;
                if ((!member.native || item.native === false) && (item.type !== 'function' || item.instance)) return true; // source-owned JS instance fields/closures
                while (target) {
                    if (Object.getOwnPropertyDescriptor(target, item.name)) return true;
                    target = Object.getPrototypeOf(target);
                }
                return false;
            });
            if (member.type === 'class' || member.type === 'function') return;
            var descriptor = Object.getOwnPropertyDescriptor(exports, member.name);
            // Constants can vary with the build. Accessors remain unevaluated.
            if (member.readonly && descriptor && own.call(descriptor, 'value') &&
                ['number', 'boolean', 'string'].indexOf(typeof descriptor.value) >= 0)
                member.value = descriptor.value;
            else delete member.value;
        });
        return runtimeProfile ? project(api) : api;
    }
/* @pdg-member
{
  "name": "pdg.getInterfaceMetadata",
  "type": "function",
  "brief": "return an independent structured interface description without invoking engine code",
  "returns": "object",
  "params": [
    {
      "name": "interfaceName",
      "type": "string",
      "optional": true,
      "default_value": "undefined"
    },
    {
      "name": "memberName",
      "type": "string",
      "optional": true,
      "default_value": "undefined"
    }
  ]
}
*/
    function getInterfaceMetadata(owner, member) {
        if (owner === undefined) {
            if (member !== undefined) throw TypeError('A member query requires an interface name');
            return inventory();
        }
        if (typeof owner !== 'string' || (member !== undefined && typeof member !== 'string'))
            throw TypeError('Interface and member names must be strings');
        var api = inventory();
        var item = owner === 'pdg' ? api : api.interface.filter(function(item) { return item.name === owner; })[0];
        if (!item) throw RangeError('Unknown interface: ' + owner);
        if (member !== undefined) {
            item = (item.interface || []).filter(function(item) { return item.name === member; })[0];
            if (!item) throw RangeError('Unknown interface member: ' + owner + '.' + member);
        }
        return item;
    }
/* @pdg-member
{
  "name": "pdg.describeInterface",
  "type": "function",
  "brief": "format a structured interface description as readable signatures",
  "returns": "string",
  "params": [
    {
      "name": "interfaceName",
      "type": "string",
      "optional": true,
      "default_value": "undefined"
    },
    {
      "name": "memberName",
      "type": "string",
      "optional": true,
      "default_value": "undefined"
    }
  ]
}
*/
    function describeInterface(owner, member) {
        function describe(item) {
            if (item.type === 'module' || item.type === 'class')
                return item.name + '\n' + item.interface.map(describe).join('\n');
            if (item.type !== 'function' && item.type !== 'constructor') return item.type + ' ' + item.name;
            var variants = Array.isArray(item.params[0]) ? item.params : [item.params];
            return variants.map(function(params) {
                return (item.returns || 'undefined') + ' ' + item.name + '(' + params.map(function(param) {
                    return param.type + ' ' + param.name +
                        (param.optional ? ' = ' + param.default_value : '');
                }).join(', ') + ')' + (item.brief ? ' - ' + item.brief : '');
            }).join('\n');
        }
        return describe(getInterfaceMetadata(owner, member));
    }
    exports.getInterfaceMetadata = getInterfaceMetadata;
    exports.describeInterface = describeInterface;
}

exports.install = install;
exports.project = project;

/* @pdg-schema
{
  "name": "InterfaceMetadata",
  "value": {
    "kind": "record",
    "fields": {
      "name": {
        "type": "string"
      },
      "type": {
        "type": "string"
      },
      "interface": {
        "items": {
          "schema": "InterfaceMetadata"
        },
        "optional": true
      },
      "params": {
        "one_of": [
          {
            "items": {
              "schema": "ParameterMetadata"
            }
          },
          {
            "items": {
              "items": {
                "schema": "ParameterMetadata"
              }
            }
          }
        ],
        "optional": true
      },
      "returns": {
        "type": "string",
        "optional": true
      },
      "brief": {
        "type": "string",
        "optional": true
      },
      "implements": {
        "items": {
          "type": "string"
        },
        "optional": true
      },
      "schemas": {
        "values": {
          "schema": "JSONValue"
        },
        "optional": true
      },
      "runtime_profile": {
        "schema": "RuntimeProfile",
        "optional": true
      }
    },
    "additional_properties": {
      "builtin": "unknown"
    },
    "description": "An independent metadata module, class or member record. Extension fields contain JSON metadata."
  }
}
*/

/* @pdg-schema
{
  "name": "ParameterMetadata",
  "value": {
    "kind": "record",
    "fields": {
      "name": {
        "type": "string"
      },
      "type": {
        "type": "string"
      },
      "optional": {
        "type": "boolean",
        "optional": true
      },
      "default_value": {
        "type": "string",
        "optional": true
      }
    },
    "additional_properties": {
      "builtin": "unknown"
    }
  }
}
*/

/* @pdg-contract
{
  "name": "pdg.getInterfaceMetadata",
  "value": {
    "returns": {
      "schema": "InterfaceMetadata",
      "ownership": "owned"
    }
  }
}
*/

/* @pdg-schema
{
  "name": "RuntimeProfile",
  "value": {
    "kind": "record",
    "fields": {
      "runtime": {
        "type": "string"
      },
      "capabilities": {
        "values": {
          "type": "boolean"
        }
      },
      "scope": {
        "type": "string"
      }
    }
  }
}
*/
