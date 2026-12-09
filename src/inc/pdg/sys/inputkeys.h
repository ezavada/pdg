#ifndef PDG_INPUT_KEYS_H_INCLUDED
#define PDG_INPUT_KEYS_H_INCLUDED
#include "pdg/sys/platform.h"
#include <string>
#include <map>
namespace pdg {
// GLFW logical constants identify physical keys independently of the active text layout.
inline std::string inputPhysicalKeyFromGlfw(int key) {
    if(key>=65 && key<=90)return "Key"+std::string(1,char(key));
    if(key>=48 && key<=57)return "Digit"+std::string(1,char(key));
    if(key>=290 && key<=313)return "F"+std::to_string(key-289);
    if(key>=320 && key<=329)return "Numpad"+std::to_string(key-320);
    static const std::map<int,std::string> keys={{32,"Space"},{256,"Escape"},{257,"Enter"},{258,"Tab"},{259,"Backspace"},
        {260,"Insert"},{261,"Delete"},{262,"ArrowRight"},{263,"ArrowLeft"},{264,"ArrowDown"},{265,"ArrowUp"},
        {266,"PageUp"},{267,"PageDown"},{268,"Home"},{269,"End"},{280,"CapsLock"},
        {340,"ShiftLeft"},{344,"ShiftRight"},{341,"ControlLeft"},{345,"ControlRight"},{342,"AltLeft"},{346,"AltRight"},{343,"MetaLeft"},{347,"MetaRight"},
        {45,"Minus"},{61,"Equal"},{91,"BracketLeft"},{93,"BracketRight"},{92,"Backslash"},{59,"Semicolon"},{39,"Quote"},{96,"Backquote"},{44,"Comma"},{46,"Period"},{47,"Slash"},
        {330,"NumpadDecimal"},{331,"NumpadDivide"},{332,"NumpadMultiply"},{333,"NumpadSubtract"},{334,"NumpadAdd"},{335,"NumpadEnter"}};
    auto i=keys.find(key);return i==keys.end()?"":i->second;
}
inline std::string inputPhysicalKeyFromNative(int key) {
#if defined(PLATFORM_MACOSX)
    static const std::map<int,std::string> keys={{0,"KeyA"},{1,"KeyS"},{2,"KeyD"},{3,"KeyF"},{4,"KeyH"},{5,"KeyG"},{6,"KeyZ"},{7,"KeyX"},{8,"KeyC"},{9,"KeyV"},{11,"KeyB"},
        {12,"KeyQ"},{13,"KeyW"},{14,"KeyE"},{15,"KeyR"},{16,"KeyY"},{17,"KeyT"},{18,"Digit1"},{19,"Digit2"},{20,"Digit3"},{21,"Digit4"},{22,"Digit6"},{23,"Digit5"},
        {24,"Equal"},{25,"Digit9"},{26,"Digit7"},{27,"Minus"},{28,"Digit8"},{29,"Digit0"},{30,"BracketRight"},{31,"KeyO"},{32,"KeyU"},{33,"BracketLeft"},{34,"KeyI"},
        {35,"KeyP"},{36,"Enter"},{37,"KeyL"},{38,"KeyJ"},{39,"Quote"},{40,"KeyK"},{41,"Semicolon"},{42,"Backslash"},{43,"Comma"},{44,"Slash"},{45,"KeyN"},{46,"KeyM"},
        {47,"Period"},{48,"Tab"},{49,"Space"},{50,"Backquote"},{51,"Backspace"},{53,"Escape"},{54,"MetaRight"},{55,"MetaLeft"},{56,"ShiftLeft"},{60,"ShiftRight"},
        {57,"CapsLock"},{58,"AltLeft"},{61,"AltRight"},{59,"ControlLeft"},{62,"ControlRight"},{123,"ArrowLeft"},{124,"ArrowRight"},{125,"ArrowDown"},{126,"ArrowUp"},
        {115,"Home"},{119,"End"},{116,"PageUp"},{121,"PageDown"},{117,"Delete"},{114,"Help"},
        {122,"F1"},{120,"F2"},{99,"F3"},{118,"F4"},{96,"F5"},{97,"F6"},{98,"F7"},{100,"F8"},{101,"F9"},{109,"F10"},{103,"F11"},{111,"F12"}};
    auto i=keys.find(key);return i==keys.end()?"":i->second;
#elif defined(PLATFORM_WIN32)
    // Use this only as a fallback for raw synthetic virtual-key events. Real Windows
    // input supplies a physical scan code via inputPhysicalKeyFromWindowsScan().
    if(key>=65&&key<=90)return "Key"+std::string(1,char(key));
    if(key>=48&&key<=57)return "Digit"+std::string(1,char(key));
    if(key>=112&&key<=135)return "F"+std::to_string(key-111);
    static const std::map<int,std::string> keys={{0x2f,"Help"},{32,"Space"},{13,"Enter"},{27,"Escape"},{9,"Tab"},{8,"Backspace"},{37,"ArrowLeft"},{38,"ArrowUp"},{39,"ArrowRight"},{40,"ArrowDown"},
        {160,"ShiftLeft"},{161,"ShiftRight"},{162,"ControlLeft"},{163,"ControlRight"},{164,"AltLeft"},{165,"AltRight"},{91,"MetaLeft"},{92,"MetaRight"}};
    auto i=keys.find(key);return i==keys.end()?"":i->second;
#else
    return inputPhysicalKeyFromGlfw(key);
#endif
}
inline std::string inputPhysicalKeyFromWindowsScan(int scan) {
    static const std::map<int,std::string> keys={{1,"Escape"},{2,"Digit1"},{3,"Digit2"},{4,"Digit3"},{5,"Digit4"},{6,"Digit5"},{7,"Digit6"},{8,"Digit7"},{9,"Digit8"},{10,"Digit9"},{11,"Digit0"},
        {12,"Minus"},{13,"Equal"},{14,"Backspace"},{15,"Tab"},{16,"KeyQ"},{17,"KeyW"},{18,"KeyE"},{19,"KeyR"},{20,"KeyT"},{21,"KeyY"},{22,"KeyU"},{23,"KeyI"},{24,"KeyO"},{25,"KeyP"},
        {26,"BracketLeft"},{27,"BracketRight"},{28,"Enter"},{29,"ControlLeft"},{30,"KeyA"},{31,"KeyS"},{32,"KeyD"},{33,"KeyF"},{34,"KeyG"},{35,"KeyH"},{36,"KeyJ"},{37,"KeyK"},{38,"KeyL"},
        {39,"Semicolon"},{40,"Quote"},{41,"Backquote"},{42,"ShiftLeft"},{43,"Backslash"},{44,"KeyZ"},{45,"KeyX"},{46,"KeyC"},{47,"KeyV"},{48,"KeyB"},{49,"KeyN"},{50,"KeyM"},
        {51,"Comma"},{52,"Period"},{53,"Slash"},{54,"ShiftRight"},{56,"AltLeft"},{57,"Space"},{58,"CapsLock"},
        {0x11c,"NumpadEnter"},{0x11d,"ControlRight"},{0x138,"AltRight"},{0x147,"Home"},{0x148,"ArrowUp"},{0x149,"PageUp"},{0x14b,"ArrowLeft"},{0x14d,"ArrowRight"},
        {0x14f,"End"},{0x150,"ArrowDown"},{0x151,"PageDown"},{0x152,"Insert"},{0x153,"Delete"},{0x15b,"MetaLeft"},{0x15c,"MetaRight"}};
    if(scan>=59&&scan<=68)return "F"+std::to_string(scan-58);
    if(scan==87)return "F11";if(scan==88)return "F12";
    auto i=keys.find(scan);return i==keys.end()?"":i->second;
}
}
#endif
