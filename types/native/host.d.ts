// Generated host utility augmentation. Import explicitly to opt in.
import "./index";
declare module "./index" {
    function captureConsole(): void;

    /**
     * start a REPL server on a TCP port
     * @param port - Defaults to 5757.
     */
    function openCommandPort(port?: number): void;

    /**
     * open a pdg console window
     */
    function openConsole(): void;

    /**
     * start node-inspector and open a debugger window in your browser
     */
    function openDebugger(): void;
}
