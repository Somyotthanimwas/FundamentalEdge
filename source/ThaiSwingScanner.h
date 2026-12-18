#ifndef THAI_SWING_SCANNER_H
#define THAI_SWING_SCANNER_H
#include <filesystem>
class ThaiSwingScanner {
public:
 static bool Run(const std::filesystem::path& projectDir,const std::filesystem::path& ohlcCsvPath);
};
#endif
