#include <fstream>
#include <cctype>
#include <string>
#include <iomanip>

#include "JsonParser.h"
#include "Core/arithmetics.h"
#include "Json.h"

Json JsonParser::parse(std::string filename) {
  std::ifstream file(filename);

  if (!file)
    return nullptr;

  return parse(file);
}

Json JsonParser::parse(std::ifstream& file) {
  int ch;
  do
    ch = file.get();
  while (ch != std::char_traits<char>::eof() && std::isspace(ch));

  if (ch == std::char_traits<char>::eof())
    return nullptr;

  file.unget();

  if (std::isdigit(ch) || ch == '-' || ch == '.')
    return parseNum(file);
  if (ch == '"')
    return parseStr(file);
  if (ch == 't' || ch == 'f')
    return parseBool(file);
  if (ch == '[')
    return parseArr(file);
  if (ch == '{')
    return parseObj(file);
  if (ch == 'n')
    return parseNull(file);

  return nullptr;
}

f64 JsonParser::parseNum(std::ifstream& file) {
  f64 json;
  file >> json;
  return json;
}

std::string JsonParser::parseStr(std::ifstream& file) {
  std::string json;
  file >> std::quoted(json);
  return json;
}

bool JsonParser::parseBool(std::ifstream& file) {
  if (file.get() == 't') {
    file.ignore(3);
    return true;
  }

  file.ignore(4);
  return false;
}

JsonArray JsonParser::parseArr(std::ifstream& file) {
  file.ignore(1);

  JsonArray json;
  int ch;
  do {
    do
      ch = file.get();
    while (ch != std::char_traits<char>::eof() && std::isspace(ch));

    if (ch == std::char_traits<char>::eof() || ch == ']')
      break;

    file.unget();

    json.push_back(parse(file));

    do
      ch = file.get();
    while (ch != std::char_traits<char>::eof() && std::isspace(ch));
  } while (ch == ',');
  return json;
}

JsonObject JsonParser::parseObj(std::ifstream& file) {
  file.ignore(1);

  JsonObject json;
  int ch;
  do {
    do
      ch = file.get();
    while (ch != std::char_traits<char>::eof() && std::isspace(ch));

    if (ch == std::char_traits<char>::eof() || ch == '}')
      break;

    file.unget();

    std::string key = parseStr(file);

    do
      ch = file.get();
    while (ch != std::char_traits<char>::eof() && (std::isspace(ch) || ch == ':'));

    if (ch == std::char_traits<char>::eof())
      break;

    file.unget();

    json[key] = parse(file);

    do
      ch = file.get();
    while (ch != std::char_traits<char>::eof() && std::isspace(ch));
  } while (ch == ',');
  return json;
}

std::nullptr_t JsonParser::parseNull(std::ifstream& file) {
  file.ignore(4);
  return nullptr;
}
