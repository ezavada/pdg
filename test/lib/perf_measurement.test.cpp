// c++ -std=c++20 test/lib/perf_measurement.test.cpp -o /tmp/pdg-perf-measurement && /tmp/pdg-perf-measurement
#include "../perf_tests/quick.h"
#include <cassert>
#include <iostream>
#include <fstream>
#include <filesystem>
#include <nlohmann/json.hpp>
int main() {
    perf::Quick sampler;
    assert(sampler.load(4600, "polygon") == 18400);
    assert(sampler.load(31500, "bunnies") == 47250);
    assert(!sampler.tick(0));
    assert(!sampler.tick(999));
    assert(!sampler.tick(1000));
    for (int t = 1020; t <= 4000; t += 20) assert(sampler.tick(t) == (t == 4000));
    auto result = sampler.result(150, 100, 120);
    assert(result.averageFPS == 50);
    assert(result.estimatedCapacity == 125);
    assert(result.score == 150);
    assert(result.totalFrames == 150);
    assert(result.percentile99Ms == 20);
    sampler.reset();
    bool threw = false;
    try { sampler.result(150, 100, 120); } catch (const std::runtime_error&) { threw = true; }
    assert(threw);
    // Exercise baseline parsing and report serialization with the same modern
    // JSON implementation used by the engine, without opening a GUI benchmark.
    const auto folder=std::filesystem::temp_directory_path()/
        ("pdg-perf-json-"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    std::filesystem::create_directory(folder);
    struct Cleanup {std::filesystem::path path;~Cleanup(){std::filesystem::remove_all(path);}} cleanup{folder};
    const auto baseline=(folder/"baseline.json").string();
    std::ofstream(baseline) << R"({"bunnymarkScore":31500.5})";
    const char* args[]={"benchmark","--quick"};perf::Quick quick;
    quick.init(2,args,baseline);assert(quick.baseline.at("bunnies")==31500.5);
    quick.output=(folder/"report.json").string();quick.tests["bunnies"]=result;
    quick.write("cpp-bunnymark");
    auto report=nlohmann::json::parse(std::ifstream(quick.output));
    assert(report.at("testName")=="QuickBunnyMark");
    assert(report.at("bunnymarkScore")==150);
    assert(report.at("tests").at("bunnies").at("frameTime").at("percentile99Ms")==20);
    std::ofstream(baseline) << R"({"tests":{"bitmap":{"objectsAt60FPS":100.5}}})";
    perf::Quick drawing;drawing.init(2,args,baseline);assert(drawing.baseline.at("bitmap")==100.5);
    std::ofstream(baseline) << "{invalid";
    threw=false;try{drawing.init(2,args,baseline);}catch(const std::exception&){threw=true;}assert(threw);
    std::cout << "PASS: native perf sampling and weighted extrapolation\n";
}
