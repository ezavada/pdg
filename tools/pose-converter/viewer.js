'use strict';
const fs = require('fs');
const path = require('path');
const { spawn } = require('child_process');
const { loadDrawing } = require('./load-drawing');

const args = process.argv.slice(2);
let input = path.resolve(__dirname, '../../build/pose-converter/v5');
let suppliedInput = false;
let smoke = false;
let check = false;
for (let i = 0; i < args.length; ++i) {
    if (args[i] === '--default-dir') {
        if (!args[i + 1]) throw new Error('--default-dir requires a directory');
        input = args[++i];
    } else if (args[i] === '--smoke') smoke = true;
    else if (args[i] === '--check') check = true;
    else if (args[i] === '--help' || args[i] === '-h') {
        console.log('Usage: tools/pose-converter/view [drawing.json | directory] [--smoke | --check]\n' +
            'Default: build/pose-converter/v5. Left/Right browse, B changes background, E edits in Skrybble, Escape quits.\n' +
            '--smoke renders three frames and quits; --check loads all drawings without a window.');
        process.exit(0);
    } else if (args[i].startsWith('-')) throw new Error('Unknown option: ' + args[i]);
    else {
        if (suppliedInput) throw new Error('Supply one drawing file or directory');
        input = path.resolve(args[i]);
        suppliedInput = true;
    }
}

function collect(location) {
    if (fs.statSync(location).isFile()) {
        if (!location.endsWith('.drawing.json')) throw new Error('Choose a .drawing.json file');
        return [location];
    }
    const files = [];
    for (const entry of fs.readdirSync(location, { withFileTypes: true })) {
        const child = path.join(location, entry.name);
        if (entry.isDirectory()) files.push(...collect(child));
        else if (entry.isFile() && entry.name.endsWith('.drawing.json')) files.push(child);
    }
    return files.sort();
}
if (!fs.existsSync(input)) throw new Error('Drawings not found: ' + input + '. Run the converter first.');
const files = collect(input);
if (!files.length) throw new Error('No .drawing.json files found in ' + input);
const pdg = require('pdg');
function read(file) {
    const record = JSON.parse(fs.readFileSync(file, 'utf8'));
    if (!Array.isArray(record.canvas) || record.canvas.length !== 2 ||
        !record.canvas.every(n => Number.isFinite(n) && n > 0)) throw new Error('Invalid drawing canvas: ' + file);
    const drawing = loadDrawing(pdg, record);
    const ink = loadDrawing(pdg, { ...record,
        layers: record.layers.map(layer => ({ ...layer, polygons: layer.name === 'ink' ? layer.polygons : [] })) });
    return { record, drawing, ink };
}
if (check) {
    let elements = 0;
    for (const file of files) elements += read(file).drawing.getElementCount();
    console.log('PASS: loaded ' + files.length + ' drawings (' + elements + ' polygons)');
    process.exit(0);
}
if (!pdg.gfx || pdg.gfx.getNumScreens() < 1) throw new Error('The viewer requires a GUI-enabled PDG runtime and a display.');
const screen = pdg.gfx.getScreenBounds(0);
const bounds = new pdg.Rect(Math.min(1200, screen.width() - 80), Math.min(900, screen.height() - 120));
bounds.center(screen);
const port = pdg.gfx.createWindowPort(bounds, 'PDG pose drawings — ink and cel shading');
if (!port) throw new Error('Could not create the drawing viewer window');
pdg.gfx.setTargetFPS(24);
let index = 0;
let current = read(files[index]);
let background = 0;
let frames = 0;
let editStatus = '';
let editPressed = false;
const backgrounds = ['#eef1f5', '#789aaa', '#333944'];
function editButton() {
    const area = port.getDrawingArea();
    return new pdg.Rect(area.right - 152, area.bottom - 34, area.right - 12, area.bottom - 6);
}
function editCurrentDrawing() {
    const directory = process.env.SKRYBBLE_DIR
        ? path.resolve(process.env.SKRYBBLE_DIR) : path.resolve(__dirname, '../../../skrybble');
    const script = path.join(directory, 'main.js');
    if (!fs.existsSync(script)) {
        editStatus = 'Skrybble not found; set SKRYBBLE_DIR.';
        console.error(editStatus + ' Expected: ' + script);
        return;
    }
    try {
        const child = spawn(process.execPath, [script, files[index]], {
            cwd: directory, detached: true, stdio: 'ignore'
        });
        child.on('error', error => {
            editStatus = 'Could not open Skrybble.';
            console.error(editStatus + ' ' + error.message);
        });
        child.unref();
        editStatus = 'Opened in Skrybble';
    } catch (error) {
        editStatus = 'Could not open Skrybble.';
        console.error(editStatus + ' ' + error.message);
    }
}
function navigate(delta) {
    index = (index + delta + files.length) % files.length;
    current = read(files[index]);
    editStatus = '';
    console.log((index + 1) + '/' + files.length + ': ' + path.basename(files[index]));
}
function text(value, x, y, size = 15) {
    port.drawText(value, new pdg.Point(x, y), new pdg.Attributes().fillColor('#ffffff').textSize(size));
}
function drawPanel(drawing, left, top, width, height) {
    port.drawRect(new pdg.Rect(left, top, left + width, top + height),
        new pdg.Attributes().lineStyle(pdg.lineStyle_None).fillColor(backgrounds[background]));
    const [canvasWidth, canvasHeight] = current.record.canvas;
    const scale = Math.min((width - 24) / canvasWidth, (height - 24) / canvasHeight);
    const x = left + (width - canvasWidth * scale) / 2;
    const y = top + (height - canvasHeight * scale) / 2;
    if (!drawing.empty()) {
        const content = drawing.getBounds();
        port.drawDrawing(drawing, new pdg.Rect(x + content.left * scale, y + content.top * scale,
            x + content.right * scale, y + content.bottom * scale), new pdg.Attributes());
    }
}
pdg.on(pdg.eventType_PortDraw, event => {
    if (event.port !== port) return false;
    const area = port.getDrawingArea();
    port.drawRect(area, new pdg.Attributes().lineStyle(pdg.lineStyle_None).fillColor('#202630'));
    const gap = 12;
    const panelWidth = (area.width() - 3 * gap) / 2;
    const top = area.top + 70;
    const height = Math.max(30, area.height() - 110);
    text((index + 1) + '/' + files.length + '  ' + path.basename(files[index]), area.left + gap, area.top + 22, 14);
    text('Ink', area.left + gap, area.top + 52);
    text('Ink + three cel tones', area.left + 2 * gap + panelWidth, area.top + 52);
    drawPanel(current.ink, area.left + gap, top, panelWidth, height);
    drawPanel(current.drawing, area.left + 2 * gap + panelWidth, top, panelWidth, height);
    text(editStatus || 'Left/Right: browse   B: background   E: edit   Escape: quit', area.left + gap, area.bottom - 14, 13);
    const button = editButton();
    port.drawRect(button, new pdg.Attributes().lineStyle(pdg.lineStyle_None)
        .fillColor(editPressed ? '#3c6584' : '#31516b').roundedCorners(5));
    text('Edit in Skrybble', button.left + 12, button.top + 19, 14);
    if (smoke && ++frames === 3) {
        console.log('PASS: viewer rendered ink and cel shading for ' + path.basename(files[index]) + ' (3 frames)');
        pdg.quit();
    }
    return true;
});
pdg.on(pdg.eventType_KeyPress, event => {
    if (event.unicode === pdg.key_Escape) pdg.quit();
    else if (event.unicode === pdg.key_RightArrow) navigate(1);
    else if (event.unicode === pdg.key_LeftArrow) navigate(-1);
    else if (event.unicode === 98 || event.unicode === 66) background = (background + 1) % backgrounds.length;
    else if (event.unicode === 101 || event.unicode === 69) editCurrentDrawing();
    else return false;
    return true;
});
pdg.on(pdg.eventType_MouseDown, event => {
    if (event.rightButton || (event.buttonNumber !== undefined && event.buttonNumber !== 0) ||
        !editButton().contains(event.mousePos)) return false;
    editPressed = true;
    return true;
});
pdg.on(pdg.eventType_MouseUp, event => {
    if (!editPressed) return false;
    editPressed = false;
    if (editButton().contains(event.mousePos)) editCurrentDrawing();
    return true;
});
console.log('Loaded ' + files.length + ' drawings. Left/Right browse; B changes background; E edits in Skrybble; Escape quits.');
pdg.run();
