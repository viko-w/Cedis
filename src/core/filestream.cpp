#include <core/filestream.hpp>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <ios>
#include <iostream>
#include <sys/types.h>
#include <vector>

namespace cedis {
    std::string getFileContents(const char *filename){
        std::ifstream in(filename, std::ios::binary);
        if(in){
            std::string contents;
            in.seekg(0, std::ios::end);
            contents.resize(in.tellg());
            in.seekg(0, std::ios::beg);
            in.read(&contents[0], contents.size());
            in.close();

            return (contents);
        }
        throw(errno);
    }

    std::vector<uint8_t> getFileBytes(const char *filename, std::optional<size_t> offsetBytes, std::optional<size_t> readLength){
        std::ifstream file (filename, std::ios::binary);
        std::vector<uint8_t> bytes;
        if(!file){
            std::cerr << "Unable to open file " << filename;
            return {};
        }
        file.seekg(0, std::ios::end);
        size_t fileLength;
        auto end = file.tellg();
        if(end < 0){
            std::cerr << "Unable to determine file size of " << filename;
            return {};
        }
        fileLength = end;

        if(!offsetBytes) offsetBytes = 0;
        else if(offsetBytes.value() > fileLength){
            std::cerr << "Offset " << offsetBytes.value() <<  " is out of bounds";
            return {};
        }

        size_t availableBytes = fileLength - offsetBytes.value();

        if(!readLength || readLength.value() > availableBytes) readLength = availableBytes;

        bytes.resize(readLength.value());

        file.seekg(offsetBytes.value(), std::ios::beg);
        file.read((char*)(bytes.data()), bytes.size());

        return bytes;
    }
}