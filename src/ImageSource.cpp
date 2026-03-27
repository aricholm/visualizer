#include "ImageSource.hpp"

ImageSource::ImageSource(const std::string& path) {
    tex.loadFromFile(path);
}