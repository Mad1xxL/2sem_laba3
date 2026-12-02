#pragma once

#include <fstream>
#include <string>


// Открытие файла (если не открылся — исключение runtime_error)
std::ofstream OpenForWrite(const std::string& filename);
std::ifstream OpenForRead(const std::string& filename);

// Бинарный формат
void WriteInt(std::ofstream& out, int value);
int ReadInt(std::ifstream& in);
void WriteString(std::ofstream& out, const std::string& value);
std::string ReadString(std::ifstream& in);

// Текстовый формат
std::string ReadLine(std::ifstream& in);
int ReadCount(std::ifstream& in);
