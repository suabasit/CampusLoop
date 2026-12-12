#include "services/FileDialog.h"

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <commdlg.h>
#pragma comment(lib, "comdlg32.lib")

bool FileDialog::isAvailable()
{
    return true;
}

bool FileDialog::pickPicture(std::string& path)
{
    wchar_t buffer[1024];
    buffer[0] = L'\0';

    OPENFILENAMEW dialog;
    ZeroMemory(&dialog, sizeof(dialog));
    dialog.lStructSize = sizeof(dialog);
    dialog.hwndOwner = GetActiveWindow();
    dialog.lpstrFilter = L"Pictures (*.png, *.jpg, *.jpeg, *.bmp, *.gif, *.webp)\0*.png;*.jpg;*.jpeg;*.bmp;*.gif;*.webp;*.tif;*.tiff\0All files\0*.*\0";
    dialog.lpstrFile = buffer;
    dialog.nMaxFile = 1024;
    dialog.lpstrTitle = L"Choose a picture";
    dialog.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR | OFN_HIDEREADONLY;

    if (!GetOpenFileNameW(&dialog))
    {
        return false;
    }
    int needed = WideCharToMultiByte(CP_UTF8, 0, buffer, -1, nullptr, 0, nullptr, nullptr);
    if (needed <= 1)
    {
        return false;
    }
    char* utf8 = new char[needed];
    WideCharToMultiByte(CP_UTF8, 0, buffer, -1, utf8, needed, nullptr, nullptr);
    path = utf8;
    delete[] utf8;
    return !path.empty();
}

#elif defined(__EMSCRIPTEN__)
#include <emscripten.h>

// The browser decodes the file, so any format it can show is accepted. The
// picture is shrunk and written to the in-memory disk as a .png.
EM_JS(void, pageChoosePicture, (), {
    const input = document.createElement('input');
    input.type = 'file';
    input.accept = 'image/*';
    input.onchange = async () => {
        if (!input.files.length) return;
        try {
            const bitmap = await createImageBitmap(input.files[0]);
            const ratio = Math.min(1, 1080 / Math.max(bitmap.width, bitmap.height));
            const canvas = document.createElement('canvas');
            canvas.width = Math.max(1, Math.round(bitmap.width * ratio));
            canvas.height = Math.max(1, Math.round(bitmap.height * ratio));
            canvas.getContext('2d').drawImage(bitmap, 0, 0, canvas.width, canvas.height);
            const blob = await new Promise((done) => canvas.toBlob(done, 'image/png'));
            FS.writeFile('/tmp/picked.png', new Uint8Array(await blob.arrayBuffer()));
            Module.pickedPicture = true;
        } catch (problem) {
            console.error('Could not read that picture', problem);
        }
    };
    input.click();
});
EM_JS(int, pageTakePicture, (), {
    const ready = Module.pickedPicture ? 1 : 0;
    Module.pickedPicture = false;
    return ready;
});

bool FileDialog::isAvailable()
{
    return true;
}

bool FileDialog::pickPicture(std::string& path)
{
    path = "";
    pageChoosePicture();
    return false;
}

#else

bool FileDialog::isAvailable()
{
    return false;
}

bool FileDialog::pickPicture(std::string& path)
{
    path = "";
    return false;
}

#endif

std::string FileDialog::picked = "";

void FileDialog::open()
{
    std::string path;
    if (pickPicture(path))
    {
        picked = path;
    }
}

bool FileDialog::takePicked(std::string& path)
{
#ifdef __EMSCRIPTEN__
    if (pageTakePicture())
    {
        picked = "/tmp/picked.png";
    }
#endif
    if (picked.empty())
    {
        return false;
    }
    path = picked;
    picked = "";
    return true;
}
