#include "egamedir.h"
#include "emodsettings.h"
#include "enumbers.h"

#include <cassert>
#include <fstream>
#include <iterator>
#include <set>

std::string eGameDir::numbersPath() { return "numbers.txt"; }

static std::string read(const std::string& path) {
    std::ifstream in(path);
    return {std::istreambuf_iterator<char>(in), {}};
}

int main() {
    eNumbers::sLoad();
    const auto global = eModSettings::active();
    assert(global.fields.size() == 212);
    std::set<std::string> keys;
    std::vector<std::string> edits;
    for(const auto& f : global.fields) {
        assert(keys.insert(f.key).second);
        double n;
        assert(f.current() == f.standard);
        assert(f.parse(f.format(f.low), n) && n == f.low);
        assert(f.parse(f.format(f.high), n) && n == f.high);
        assert(!f.parse(f.format(f.high + 1), n));
        assert(!f.parse("", n) && !f.parse("nan", n) && !f.parse("2.2.2", n));
        if(f.integer) assert(!f.parse("1.5", n));
        edits.push_back(f.format(f.current() == f.low ? f.high : f.low));
    }
    assert(global.save(edits));
    eNumbers::sLoad();
    for(size_t i = 0; i < edits.size(); ++i)
        assert(eModSetting::format(global.fields[i].current()) == edits[i]);
    const auto original = read(global.path);
    edits[0] = "-1";
    assert(!global.save(edits) && read(global.path) == original);

    std::ofstream("adventure.txt") << "; keep\nother \"foo\"\nwage_mult_d \"2\"\n";
    eNumbers::sLoad("adventure.txt");
    const auto local = eModSettings::active();
    edits.clear();
    for(const auto& f : local.fields) {
        if(f.key == "wage_mult_d") edits.emplace_back("1.25");
        else if(f.key == "day_length_i") edits.emplace_back("500");
        else edits.push_back(f.format(f.current()));
    }
    assert(local.save(edits));
    assert(read(global.path) == original);
    assert(read(local.path) == "; keep\nother \"foo\"\nwage_mult_d \"1.25\"\nday_length_i \"500\"\n");
    eNumbers::sLoad(local.path);
    assert(eNumbers::sWageMultiplier == 1.25 && eNumbers::sDayLength == 500);
}
