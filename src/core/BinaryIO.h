#pragma once
#include <iostream>
#include <string>
#include "core/Serializable.h"

class BinaryIO
{
public:
    static void writeInt(std::ostream& out, int value);
    static int readInt(std::istream& in);

    static void writeLong(std::ostream& out, long long value);
    static long long readLong(std::istream& in);

    static void writeBool(std::ostream& out, bool value);
    static bool readBool(std::istream& in);

    static void writeByte(std::ostream& out, unsigned char value);
    static unsigned char readByte(std::istream& in);

    static void writeString(std::ostream& out, const std::string& value);
    static std::string readString(std::istream& in);

    static void writeHeader(std::ostream& out, int version, int count);
    static void readHeader(std::istream& in, int& version, int& count);

    static void writeRecord(std::ostream& out, unsigned char tag, const Serializable& item);
    static unsigned char readRecord(std::istream& in, std::string& block);
};