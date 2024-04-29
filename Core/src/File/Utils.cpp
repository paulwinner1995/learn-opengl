#include "SGE/File/Utils.h"

#include <fstream>
#include <iostream>
#include <sstream>

namespace sge {
  const std::string loadText(const std::string &filePath) {
    std::ifstream sourceFile;

    sourceFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);

    try {
      sourceFile.open(filePath);

      std::stringstream strStream;

      // Считываем содержимое файловых буферов в потоки
      strStream << sourceFile.rdbuf();
      sourceFile.close();

      // Конвертируем данные из потока в строковые переменные
      return strStream.str();
    } catch (std::ifstream::failure e) {
      std::cerr << "ERROR::FILE::READING_FAILED:" << e.code() << std::endl;
      throw e;
    }
  }
} // namespace sge
