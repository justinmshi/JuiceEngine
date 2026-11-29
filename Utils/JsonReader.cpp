#include <fstream>
#include <cctype>
#include <string>
#include <iomanip>

#include "Core/arithmetics.h"
#include "Json.h"
#include "JsonReader.h"

static Json readJson(std::ifstream& file);

static int skipWhitespace(std::ifstream& file) {
  int ch;
  do
    ch = file.get();
  while (ch != std::char_traits<char>::eof() && std::isspace(ch));
  file.unget();
  return ch;
}

static f64 readNum(std::ifstream& file) {
  f64 json;
  file >> json;
  return json;
}

static std::string readStr(std::ifstream& file) {
  std::string json;
  file >> std::quoted(json);
  return json;
}

static bool readBool(std::ifstream& file) {
  if (file.get() == 't') {
    file.ignore(3);
    return true;
  }

  file.ignore(4);
  return false;
}

static JsonArray readArr(std::ifstream& file) {
  JsonArray json;
  int ch;
  do {
    file.ignore(1);
    ch = skipWhitespace(file);
    if (ch == ']') {
      file.ignore(1);
      break;
    }
    json.push_back(readJson(file));
    ch = skipWhitespace(file);
  } while (ch == ',');
  return json;
}

static JsonObject readObj(std::ifstream& file) {
  JsonObject json;
  int ch;
  do {
    file.ignore(1);
    ch = skipWhitespace(file);
    if (ch == '}') {
      file.ignore(1);
      break;
    }
    std::string key = readStr(file);
    ch = skipWhitespace(file);
    file.ignore(1);
    ch = skipWhitespace(file);
    json[key] = readJson(file);
    ch = skipWhitespace(file);
  } while (ch == ',');
  return json;
}

static std::nullptr_t readNull(std::ifstream& file) {
  file.ignore(4);
  return nullptr;
}

static Json readJson(std::ifstream& file) {
  int ch = skipWhitespace(file);
  if (std::isdigit(ch) || ch == '-' || ch == '.')
    return readNum(file);
  if (ch == '"')
    return readStr(file);
  if (ch == 't' || ch == 'f')
    return readBool(file);
  if (ch == '[')
    return readArr(file);
  if (ch == '{')
    return readObj(file);
  if (ch == 'n')
    return readNull(file);

  return nullptr;
}

Json JsonReader::read(std::string filename) {
  std::ifstream file(filename);
  if (!file)
    return nullptr;
  return readJson(file);
}
