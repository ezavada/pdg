'use strict';
const assert = require('assert/strict');
const fs = require('fs');
const os = require('os');
const path = require('path');
const {importProse} = require('./prose');
const {generate,signatureKey} = require('./generate');
const directory = fs.mkdtempSync(path.join(os.tmpdir(),'pdg-prose-'));
try {
    // Exercise metadata parsing in a declaration-only checkout: no Node
    // submodule is present, only the installed locked tooling dependencies.
    const tools = path.join(directory, 'tools');
    fs.mkdirSync(path.join(tools, 'typescript/node_modules'), {recursive:true});
    fs.copyFileSync(path.join(__dirname, '../interface-metadata-source.js'), path.join(tools, 'interface-metadata-source.js'));
    fs.symlinkSync(path.join(__dirname, 'node_modules/acorn'), path.join(tools, 'typescript/node_modules/acorn'), process.platform === 'win32' ? 'junction' : 'dir');
    const extractor = require(path.join(tools, 'interface-metadata-source.js'));
    const javascript = path.join(directory, 'fixture.js');
    fs.writeFileSync(javascript, 'const value = 42;');
    assert.equal(extractor.extractJavaScript([javascript]).methods.size, 0);
    fs.writeFileSync(javascript, 'function {');
    assert.throws(() => extractor.extractJavaScript([javascript]), SyntaxError);

    const xml = path.join(directory,'xml'); fs.mkdirSync(xml);
    fs.writeFileSync(path.join(directory,'references.xml'),'<tagfile><compound kind="struct"><name>pdg::EasingFunction</name><filename>group_structured.html</filename><anchor>struct_easing</anchor></compound></tagfile>');
    fs.writeFileSync(path.join(xml,'fixture.xml'),`<doxygen><compounddef id="classpdg_1_1_widget"><compoundname>pdg::Widget</compoundname><sectiondef>
<memberdef id="one" kind="function"><name>accept</name><qualifiedname>pdg::Widget::accept</qualifiedname><param><type>string</type><declname>value</declname></param><briefdescription><para>Accept text with <ref refid="struct_easing">EasingFunction</ref>.</para></briefdescription><detaileddescription><para><simplesect kind="warning"><para>Keep the owner alive.</para></simplesect><parameterlist kind="param"><parameteritem><parameternamelist><parametername>value</parametername></parameternamelist><parameterdescription><para>The text.</para></parameterdescription></parameteritem></parameterlist></para><programlisting><codeline><highlight>widget.accept('hello');</highlight></codeline></programlisting></detaileddescription></memberdef>
<memberdef id="two" kind="function"><name>accept</name><qualifiedname>pdg::Widget::accept</qualifiedname><param><type>int</type><declname>value</declname></param><briefdescription><para>Accept a count.</para></briefdescription></memberdef>
</sectiondef></compounddef><compounddef id="struct_easing"><compoundname>pdg::EasingFunction</compoundname></compounddef></doxygen>`);
    const api = {vers:'test',runtime_profile:{runtime:'test'},schemas:{},interface:[{name:'Widget',type:'class',construction:{kind:'factory'},interface:[{name:'accept',type:'function',params:[[{name:'value',type:'string'}],[{name:'value',type:'number int'}]],returns:'void'}]}]};
    const prose = importProse(api,xml,directory);
    const variants = api.interface[0].interface[0].params;
    assert.match(prose[signatureKey('Widget.accept',variants[0])],/Keep the owner alive/);
    assert.match(prose[signatureKey('Widget.accept',variants[0])],/@param value - The text/);
    assert.match(prose[signatureKey('Widget.accept',variants[1])],/Accept a count/);
    const emitted = generate(api,{prose}).text;
    assert.match(emitted,/Accept text with[\s\S]*accept\(value: string\)/);
    assert.match(emitted,/javascript\/html\/group_structured\.html#struct_easing/);
    assert.match(emitted,/Accept a count\.[\s\S]*accept\(value: number\)/);
    // Duplicate overload IDs with the same identity cannot silently win.
    const source = fs.readFileSync(path.join(xml,'fixture.xml'),'utf8');
    fs.writeFileSync(path.join(xml,'duplicate.xml'),source.replace('id="one"','id="another"').replace('id="two"','id="other"'));
    assert.throws(()=>importProse(api,xml,directory),/Ambiguous Doxygen overloads/);
} finally {fs.rmSync(directory,{recursive:true,force:true});}
console.log('Doxygen overload identity, warnings, parameters and examples verified.');
