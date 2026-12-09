// The runtime import initializes globalThis.pdg before MVC modules are loaded.
import pdg = require('pdg');
import { createScreen } from './runtime-screen';
const screen = createScreen();
pdg.onShutdown(() => { screen.dispose(); return false; });
pdg.run();
