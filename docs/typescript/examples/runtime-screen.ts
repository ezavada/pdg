import type PDG = require('../../../types');
import { engine } from '../../../src/typescript/mvc-app/engine';
import { Application } from '../../../src/typescript/mvc-app/Application';
import { Controller } from '../../../src/typescript/mvc-app/Controller';
import { Button } from '../../../src/typescript/mvc-app/Button';
import { EditText } from '../../../src/typescript/mvc-app/EditText';

/** A small executable screen for initialized native, browser and iOS hosts. */
export function createScreen(port?: PDG.Port) {
    const existingPort = port || engine.gfx.getMainPort();
    const ownsPort = !existingPort;
    const drawingPort = existingPort || engine.gfx.createWindowPort(new engine.Rect(640,480),'TypeScript MVC');
    class ScreenApplication extends Application {
        _initialize(): void { this._registerEventHandlers(); }
    }
    const application = new ScreenApplication();
    const controller = new Controller(null,application,drawingPort);
    const editor = new EditText(controller,new engine.Rect(24,24,280,60));
    editor.setText('Hello, TypeScript');
    controller.addView(editor,1);
    const button = new Button(controller,new engine.Rect(24,80,144,116),2);
    button.setText('Animate');
    controller.addView(button,2);
    button.moveTo(160,80,0.4).yoyo().repeat(2);
    let disposed = false;
    return {application,controller,editor,button,dispose(): void {
        if (disposed) return;
        disposed = true;
        controller.destroy();
        application._unregisterEventHandlers();
        application.cleanup();
        if (ownsPort) engine.gfx.closeGraphicsPort(drawingPort);
    }};
}
