#ifndef PDG_INPUT_MANAGER_H_INCLUDED
#define PDG_INPUT_MANAGER_H_INCLUDED

#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace pdg {

enum class InputActionType { Button, Axis, Vector2 };
enum class InputVectorMode { Direction, Position, Delta };
enum class InputComponent { Default, X, Y };
enum class InputSource { Key, MouseButton, KeyAxis, KeyVector, PointerPosition, PointerDelta,
    PointerDrag, Wheel, TouchButton, TouchDrag, TouchStick, Programmatic };
struct InputVector { double x = 0, y = 0; };
struct InputBounds { double left = 0, top = 0, right = 0, bottom = 0; };
struct InputBinding {
    std::string id, code, negative, positive, left, right, up, down, name;
    InputSource source = InputSource::Key;
    InputComponent component = InputComponent::Default; // Axis pointer bindings default X; wheel defaults Y.
    unsigned modifiers = 0; // shift=1, control=2, alt=4, meta=8; required subset
    int button = 0;
    bool normalize = false, share = false;
    InputBounds bounds;
    std::string coordinateSpace = "port";
    double radius = 50;
};
struct InputActionState {
    bool held = false, pressed = false, released = false;
    double value = 0;
    InputVector vector;
    std::string cancellationReason;
};
using InputActionHandle = uint64_t;
/** Independent, non-consuming game-update snapshot. Keep snapshots across updates safely. */
class InputSnapshot {
public:
    InputActionState state(InputActionHandle handle) const;
    InputActionState state(const std::string& name) const;
    bool pressed(const std::string& name) const { return state(name).pressed; }
    bool held(const std::string& name) const { return state(name).held; }
    bool released(const std::string& name) const { return state(name).released; }
    double axis(const std::string& name) const { return state(name).value; }
    InputVector vector(const std::string& name) const { return state(name).vector; }
private:
    friend class InputManager;
    std::map<InputActionHandle, InputActionState> states;
    std::map<std::string, InputActionHandle> names;
};
struct InputSample {
    enum class Kind { Key, MouseButton, Pointer, Wheel, TouchBegin, TouchMove, TouchEnd,
        TouchCancel, Programmatic, FocusLost };
    Kind kind = Kind::Key;
    std::string code, name, displayLabel, coordinateSpace = "port";
    bool down = false;
    unsigned modifiers = 0;
    int button = 0;
    uint64_t contact = 0;
    double x = 0, y = 0;
};
struct InputCaptureOptions {
    std::vector<std::string> devices = {"keyboard", "mouse", "touch", "programmatic"};
    double timeoutSeconds = 10, movementThreshold = 12;
};
struct InputCaptureResult {
    std::string status = "idle"; // waiting, candidate, cancelled, timeout
    InputBinding binding;
};
struct InputConflict { std::string context, action, slot; };
struct InputReplayStatus {
    bool playing = false, finished = false;
    uint64_t frame = 0, totalFrames = 0;
    double deltaSeconds = 0;
};
/** Device-independent input actions. All operations run on the game thread.
 * Feed normalized samples before dispatching raw events. advance() is the explicit update
 * boundary: it clears edges and deltas only after returning an independent snapshot.
 */
class InputManager {
public:
    InputManager();
    ~InputManager();
    InputManager(const InputManager&) = delete;
    InputManager& operator=(const InputManager&) = delete;
    static InputManager* getSingletonInstance();
    void createContext(const std::string& name);
    InputActionHandle defineAction(const std::string& context, const std::string& name,
        InputActionType type, InputVectorMode mode = InputVectorMode::Direction);
    void bind(const std::string& context, const std::string& action, const InputBinding& binding);
    void pushContext(const std::string& context, bool modal = false);
    void popContext(const std::string& context);
    void feed(const InputSample& sample);
    void cancel(const std::string& reason = "focusLost");
    InputSnapshot advance(double deltaSeconds = -1); // -1 records measured monotonic time
    void beginRecording();
    bool isRecording() const;
    std::string getRecording() const; // independent versioned JSON input stream
    std::string drainRecordedFrames(); // JSON array of completed frames; removes them from memory
    std::string endRecording(); // includes any remaining unadvanced inputs as a final frame
    void beginReplay(const std::string& stream); // validates before mutation; restores recorded input state/bindings
    void cancelReplay(const std::string& reason = "replayCancelled");
    InputReplayStatus getReplayStatus() const;
    void beginCapture(const InputCaptureOptions& options = InputCaptureOptions());
    void cancelCapture();
    InputCaptureResult captureResult();
    std::vector<InputConflict> conflicts(const InputBinding& candidate) const;
    void overrideBinding(const std::string& context, const std::string& action,
        const std::string& slot, const InputBinding* replacement); // nullptr explicitly unbinds
    void resetOverrides(const std::string& context = "", const std::string& action = "");
    std::string exportOverrides() const;
    std::vector<std::string> importOverrides(const std::string& json); // atomic; reports unsupported slots
    std::string bindingLabel(const InputBinding& binding) const;
    void updateBounds(const std::string& context, const std::string& action,
        const std::string& slot, const InputBounds& bounds);
    // Shared native/browser script transport. Errors are returned as {error: message}.
    std::string scriptCommand(const std::string& json);
private:
    struct Impl;
    std::unique_ptr<Impl> impl;
};
} // namespace pdg
#endif
