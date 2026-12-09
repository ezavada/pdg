'use strict';

const styles = Object.freeze([
    Object.freeze({id: 'realistic', label: 'Realistic', dissolve: true, transitions: Object.freeze(['step', 'dissolve', 'tween']), defaultTransition: 'dissolve'}),
    Object.freeze({id: 'drawn', label: 'Drawn', dissolve: false, transitions: Object.freeze(['step', 'tween']), defaultTransition: 'tween'}),
    Object.freeze({id: 'anime', label: 'Anime', dissolve: false, transitions: Object.freeze(['step', 'tween']), defaultTransition: 'tween'}),
    Object.freeze({id: 'cartoon', label: 'Cartoon', dissolve: true, transitions: Object.freeze(['step', 'dissolve', 'tween']), defaultTransition: 'dissolve'})
]);
const modules = new Map();
function load(id) {
    if (!styles.some(style => style.id === id))
        throw Error('Unknown mouth style ' + id + '. Use ' + styles.map(style => style.id).join(', ') + '.');
    if (!modules.has(id) || modules.get(id).disposed) modules.set(id, createMouth({style: id}));
    return modules.get(id);
}
const {createMouth, COMPONENTS, TOOTH_IDS} = require('./component-mouth');
module.exports = {styles, load, createMouth, COMPONENTS, TOOTH_IDS};
