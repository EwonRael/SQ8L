#pragma once

#include <string>

#include "Tuning.h"

namespace sq8l {

struct ScalaTuning {
    Tuning snapshot;
    std::string scale;
    std::string mapping;
    std::string name;
    std::string scaleFile;
    std::string mappingFile;

    // An empty scale selects 12-tone equal temperament. An empty mapping maps
    // consecutive degrees to consecutive keys, with degree zero at middle C.
    void load(std::string scl, std::string kbm);
};

}  // namespace sq8l
