#include "services/ImageDecoder.h"

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <wincodec.h>
#pragma comment(lib, "windowscodecs.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "uuid.lib")

namespace
{
    const unsigned int largestSide = 12000;

    template <typename T>
    void releaseCom(T*& item)
    {
        if (item != nullptr)
        {
            item->Release();
            item = nullptr;
        }
    }
}

bool ImageDecoder::decode(const std::string& path, int& width, int& height, std::string& pixels)
{
    if (path.empty())
    {
        return false;
    }
    int needed = MultiByteToWideChar(CP_UTF8, 0, path.c_str(), -1, nullptr, 0);
    UINT codePage = CP_UTF8;
    if (needed <= 0)
    {
        codePage = CP_ACP;
        needed = MultiByteToWideChar(CP_ACP, 0, path.c_str(), -1, nullptr, 0);
    }
    if (needed <= 0)
    {
        return false;
    }
    wchar_t* widePath = new wchar_t[needed];
    MultiByteToWideChar(codePage, 0, path.c_str(), -1, widePath, needed);

    HRESULT started = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    bool ownsCom = SUCCEEDED(started);

    IWICImagingFactory* factory = nullptr;
    IWICBitmapDecoder* decoder = nullptr;
    IWICBitmapFrameDecode* frame = nullptr;
    IWICFormatConverter* converter = nullptr;
    bool ok = false;

    HRESULT result = CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&factory));
    if (SUCCEEDED(result))
    {
        result = factory->CreateDecoderFromFilename(widePath, nullptr, GENERIC_READ, WICDecodeMetadataCacheOnDemand, &decoder);
    }
    if (SUCCEEDED(result))
    {
        result = decoder->GetFrame(0, &frame);
    }
    if (SUCCEEDED(result))
    {
        result = factory->CreateFormatConverter(&converter);
    }
    if (SUCCEEDED(result))
    {
        result = converter->Initialize(frame, GUID_WICPixelFormat32bppRGBA, WICBitmapDitherTypeNone, nullptr, 0.0, WICBitmapPaletteTypeCustom);
    }
    UINT frameWidth = 0;
    UINT frameHeight = 0;
    if (SUCCEEDED(result))
    {
        result = converter->GetSize(&frameWidth, &frameHeight);
    }
    if (SUCCEEDED(result) && frameWidth > 0 && frameHeight > 0 && frameWidth <= largestSide && frameHeight <= largestSide)
    {
        UINT stride = frameWidth * 4;
        UINT total = stride * frameHeight;
        pixels.assign(total, '\0');
        result = converter->CopyPixels(nullptr, stride, total, reinterpret_cast<BYTE*>(&pixels[0]));
        if (SUCCEEDED(result))
        {
            width = static_cast<int>(frameWidth);
            height = static_cast<int>(frameHeight);
            ok = true;
        }
    }

    releaseCom(converter);
    releaseCom(frame);
    releaseCom(decoder);
    releaseCom(factory);
    if (ownsCom)
    {
        CoUninitialize();
    }
    delete[] widePath;
    if (!ok)
    {
        pixels = "";
    }
    return ok;
}

#else

bool ImageDecoder::decode(const std::string& path, int& width, int& height, std::string& pixels)
{
    width = 0;
    height = 0;
    pixels = "";
    if (path.empty())
    {
        return false;
    }
    return false;
}

#endif
