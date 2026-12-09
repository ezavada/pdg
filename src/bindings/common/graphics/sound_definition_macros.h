#define SOUND_IFDEF %#ifdef
#define SOUND_ELSE %#else
#define SOUND_ENDIF %#endif
#define REQUIRE_SOUND_DEFINITION_ARG(n, variable) CR \
    REQUIRE_OBJECT_ARG(n, options); CR \
    SoundEmitterDefinition variable; CR \
    auto getSoundOption=[&](const char* name) { CR \
SOUND_IFDEF PDG_USING_JAVASCRIPT_CORE CR \
        auto key=JSStringCreateWithUTF8CString(name);auto result=JSObjectGetProperty(ctx,options,key,exception);JSStringRelease(key);if(exception && *exception)throw std::invalid_argument("Unable to read sound definition");return result; CR \
SOUND_ELSE CR \
        v8::Local<v8::Value> result;if(!options->Get(isolate->GetCurrentContext(),v8::String::NewFromUtf8(isolate,name).ToLocalChecked()).ToLocal(&result))throw std::invalid_argument("Unable to read sound definition");return result; CR \
SOUND_ENDIF CR \
    }; CR \
    {auto value=getSoundOption("name");if(!VALUE_IS_UNDEFINED(value)){if(!VALUE_IS_STRING(value))throw std::invalid_argument("Expected string sound field: name");VALUE_TO_CSTRING(text,value);variable.name=text;}} CR \
    {auto value=getSoundOption("resource");if(!VALUE_IS_UNDEFINED(value)){if(!VALUE_IS_STRING(value))throw std::invalid_argument("Expected string sound field: resource");VALUE_TO_CSTRING(text,value);variable.resource=text;}} CR \
    {auto value=getSoundOption("group");if(!VALUE_IS_UNDEFINED(value)){if(!VALUE_IS_STRING(value))throw std::invalid_argument("Expected string sound field: group");VALUE_TO_CSTRING(text,value);variable.group=text;}} CR \
    {auto value=getSoundOption("script");if(!VALUE_IS_UNDEFINED(value)){if(!VALUE_IS_STRING(value))throw std::invalid_argument("Expected string sound field: script");VALUE_TO_CSTRING(text,value);variable.script=text;}} CR \
    {auto value=getSoundOption("x");if(!VALUE_IS_UNDEFINED(value)){if(!VALUE_IS_NUMBER(value))throw std::invalid_argument("Expected numeric sound field: x");const double number=VAL2NUM(value);variable.x=number;}} CR \
    {auto value=getSoundOption("y");if(!VALUE_IS_UNDEFINED(value)){if(!VALUE_IS_NUMBER(value))throw std::invalid_argument("Expected numeric sound field: y");const double number=VAL2NUM(value);variable.y=number;}} CR \
    {auto value=getSoundOption("volume");if(!VALUE_IS_UNDEFINED(value)){if(!VALUE_IS_NUMBER(value))throw std::invalid_argument("Expected numeric sound field: volume");const double number=VAL2NUM(value);variable.volume=number;}} CR \
    {auto value=getSoundOption("pitch");if(!VALUE_IS_UNDEFINED(value)){if(!VALUE_IS_NUMBER(value))throw std::invalid_argument("Expected numeric sound field: pitch");const double number=VAL2NUM(value);variable.pitch=number;}} CR \
    {auto value=getSoundOption("pan");if(!VALUE_IS_UNDEFINED(value)){if(!VALUE_IS_NUMBER(value))throw std::invalid_argument("Expected numeric sound field: pan");const double number=VAL2NUM(value);variable.pan=number;}} CR \
    {auto value=getSoundOption("from");if(!VALUE_IS_UNDEFINED(value)){if(!VALUE_IS_NUMBER(value))throw std::invalid_argument("Expected numeric sound field: from");const double number=VAL2NUM(value);variable.from=number;}} CR \
    {auto value=getSoundOption("length");if(!VALUE_IS_UNDEFINED(value)){if(!VALUE_IS_NUMBER(value))throw std::invalid_argument("Expected numeric sound field: length");const double number=VAL2NUM(value);variable.length=number;}} CR \
    {auto value=getSoundOption("pausePolicy");if(!VALUE_IS_UNDEFINED(value)){if(!VALUE_IS_NUMBER(value))throw std::invalid_argument("Expected numeric sound field: pausePolicy");const double number=VAL2NUM(value);if(!std::isfinite(number) || number!=std::floor(number) || number<0 || number>2)throw std::invalid_argument("Expected sound enum field: pausePolicy");variable.pausePolicy=number;}} CR \
    {auto value=getSoundOption("spatialMode");if(!VALUE_IS_UNDEFINED(value)){if(!VALUE_IS_NUMBER(value))throw std::invalid_argument("Expected numeric sound field: spatialMode");const double number=VAL2NUM(value);if(!std::isfinite(number) || number!=std::floor(number) || number<0 || number>2)throw std::invalid_argument("Expected sound enum field: spatialMode");variable.spatialMode=number;}} CR \
    {auto value=getSoundOption("looping");if(!VALUE_IS_UNDEFINED(value)){if(!VALUE_IS_BOOL(value))throw std::invalid_argument("Expected boolean sound field: looping");variable.looping=VAL2BOOL(value);}} CR \
    {auto value=getSoundOption("startOnActivation");if(!VALUE_IS_UNDEFINED(value)){if(!VALUE_IS_BOOL(value))throw std::invalid_argument("Expected boolean sound field: startOnActivation");variable.startOnActivation=VAL2BOOL(value);}} CR \
    {auto value=getSoundOption("distanceGain");if(!VALUE_IS_UNDEFINED(value)){if(!VALUE_IS_BOOL(value))throw std::invalid_argument("Expected boolean sound field: distanceGain");variable.distanceGain=VAL2BOOL(value);}} CR \
    {auto value=getSoundOption("automaticPan");if(!VALUE_IS_UNDEFINED(value)){if(!VALUE_IS_BOOL(value))throw std::invalid_argument("Expected boolean sound field: automaticPan");variable.automaticPan=VAL2BOOL(value);}} CR \
    {auto value=getSoundOption("doppler");if(!VALUE_IS_UNDEFINED(value)){if(!VALUE_IS_BOOL(value))throw std::invalid_argument("Expected boolean sound field: doppler");variable.doppler=VAL2BOOL(value);}} CR \
    {auto value=getSoundOption("finishOneShot");if(!VALUE_IS_UNDEFINED(value)){if(!VALUE_IS_BOOL(value))throw std::invalid_argument("Expected boolean sound field: finishOneShot");variable.finishOneShot=VAL2BOOL(value);}} CR \
    {auto value=getSoundOption("playbackRate");if(!VALUE_IS_UNDEFINED(value)){if(!VALUE_IS_NUMBER(value))throw std::invalid_argument("Expected numeric sound field: playbackRate");variable.playbackRate=VAL2NUM(value);}} CR \
    {auto value=getSoundOption("followAnimClock");if(!VALUE_IS_UNDEFINED(value)){if(!VALUE_IS_BOOL(value))throw std::invalid_argument("Expected boolean sound field: followAnimClock");variable.followAnimClock=VAL2BOOL(value);}} CR \
    variable.validate();
