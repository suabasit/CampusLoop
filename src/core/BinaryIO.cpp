#include "core/BinaryIO.h"
#include "core/Exceptions.h"
#include <sstream>

void BinaryIO::writeInt(std::ostream& out, int value)
{
    out.write(reinterpret_cast<const char*>(&value), sizeof(value));
    if (!out)
    {
        throw FileException("Could not write to file");
    }
}

int BinaryIO::readInt(std::istream& in)
{
    int value = 0;
    in.read(reinterpret_cast<char*>(&value), sizeof(value));
    if (!in)
    {
        throw FileException("File ended too early");
    }
    return value;
}

void BinaryIO::writeLong(std::ostream& out, long long value)
{
    out.write(reinterpret_cast<const char*>(&value), sizeof(value));
    if (!out)
    {
        throw FileException("Could not write to file");
    }
}

long long BinaryIO::readLong(std::istream& in)
{
    long long value = 0;
    in.read(reinterpret_cast<char*>(&value), sizeof(value));
    if (!in)
    {
        throw FileException("File ended too early");
    }
    return value;
}

void BinaryIO::writeBool(std::ostream& out, bool value)
{
    unsigned char flag = 0;
    if (value)
    {
        flag = 1;
    }
    writeByte(out, flag);
}

bool BinaryIO::readBool(std::istream& in)
{
    unsigned char flag = readByte(in);
    if (flag == 1)
    {
        return true;
    }
    return false;
}

void BinaryIO::writeByte(std::ostream& out, unsigned char value)
{
    out.write(reinterpret_cast<const char*>(&value), sizeof(value));
    if (!out)
    {
        throw FileException("Could not write to file");
    }
}

unsigned char BinaryIO::readByte(std::istream& in)
{
    unsigned char value = 0;
    in.read(reinterpret_cast<char*>(&value), sizeof(value));
    if (!in)
    {
        throw FileException("File ended too early");
    }
    return value;
}

void BinaryIO::writeString(std::ostream& out, const std::string& value)
{
    writeInt(out, static_cast<int>(value.length()));
    if (value.length() > 0)
    {
        out.write(value.c_str(), value.length());
    }
    if (!out)
    {
        throw FileException("Could not write to file");
    }
}

std::string BinaryIO::readString(std::istream& in)
{
    int length = readInt(in);
    if (length < 0 || length > 1000000)
    {
        throw FileException("A text field in the file is damaged");
    }
    std::string value(length, '\0');
    if (length > 0)
    {
        in.read(&value[0], length);
        if (!in)
        {
            throw FileException("File ended too early");
        }
    }
    return value;
}

void BinaryIO::writeHeader(std::ostream& out, int version, int count)
{
    out.write("FTG1", 4);
    writeInt(out, version);
    writeInt(out, count);
}

void BinaryIO::readHeader(std::istream& in, int& version, int& count)
{
    char magic[4] = { 0, 0, 0, 0 };
    in.read(magic, 4);
    if (!in)
    {
        throw FileException("File is empty or too short");
    }
    if (magic[0] != 'F' || magic[1] != 'T' || magic[2] != 'G' || magic[3] != '1')
    {
        throw FileException("File is not a CampusLoop data file");
    }
    version = readInt(in);
    count = readInt(in);
    if (count < 0)
    {
        throw FileException("Record count in the file is damaged");
    }
}

void BinaryIO::writeRecord(std::ostream& out, unsigned char tag, const Serializable& item)
{
    std::ostringstream buffer(std::ios::out | std::ios::binary);
    item.write(buffer);
    std::string bytes = buffer.str();

    writeByte(out, tag);
    writeInt(out, static_cast<int>(bytes.length()));
    if (bytes.length() > 0)
    {
        out.write(bytes.c_str(), bytes.length());
    }
    if (!out)
    {
        throw FileException("Could not write to file");
    }
}

unsigned char BinaryIO::readRecord(std::istream& in, std::string& block)
{
    unsigned char tag = readByte(in);
    int size = readInt(in);
    if (size < 0 || size > 10000000)
    {
        throw FileException("A record in the file is damaged");
    }
    block.assign(size, '\0');
    if (size > 0)
    {
        in.read(&block[0], size);
        if (!in)
        {
            throw FileException("File ended too early");
        }
    }
    return tag;
}