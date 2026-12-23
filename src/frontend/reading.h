#pragma once
#include <string>
namespace reading {
// Output buffer must hold 112 * 18 floats. Single caller only.
// Raw A34 features, including lowercase i/u and unscaled question flags.
int convertRaw(const std::string&,float*,std::string&,std::string&,std::string&,std::string* accent=nullptr);
int convert(const std::string& text, float* output, std::string& kana,
            std::string& sequence, std::string& error,
            std::string* accent = nullptr);
}
