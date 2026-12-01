#pragma once
// ============================================================================
//  console_io.h — русский текст в консоли Windows без возни с кодировками.
//
//  Как пользоваться (ничего больше настраивать не нужно):
//      1) подключи этот файл в начале своей программы:
//             #include "console_io.h"
//         (если используешь сокеты — подключай ПОСЛЕ <winsock2.h>)
//      2) вывод через cout/printf работает сразу: кодировка консоли
//         переключается на UTF-8 ещё до входа в main();
//      3) строку с клавиатуры читай так:
//             string line;
//             if (!readLineUtf8(line)) break;   // false = консоль закрылась
//         вместо getline(cin, line) — обычный cin портит русские буквы.
//
//  Всё это — обычные вызовы Windows API, просто спрятанные в один файл,
//  чтобы не засорять код программы.
// ============================================================================

#include <string>
#include <windows.h>

namespace console_io {

namespace detail {

    // Конструктор этого объекта выполняется до main() и включает вывод в UTF-8.
    struct Utf8OutputSetup
    {
        Utf8OutputSetup()
        {
            SetConsoleOutputCP(CP_UTF8);
        }
    };
    [[maybe_unused]] inline const Utf8OutputSetup utf8OutputSetup;

    inline std::string toUtf8(const std::wstring& w)
    {
        if (w.empty()) {
            return std::string();
        }
        const int size = WideCharToMultiByte(CP_UTF8, 0, w.c_str(),
                                             static_cast<int>(w.size()),
                                             nullptr, 0, nullptr, nullptr);
        std::string result(static_cast<size_t>(size), '\0');
        WideCharToMultiByte(CP_UTF8, 0, w.c_str(), static_cast<int>(w.size()),
                            result.data(), size, nullptr, nullptr);
        return result;
    }

} // namespace detail

    // Прочитать строку целиком (до Enter) и получить её уже в UTF-8.
    // Возвращает false, если читать больше нечего (консоль закрыли / Ctrl+Z).
    inline bool readLineUtf8(std::string& out)
    {
        HANDLE h = GetStdHandle(STD_INPUT_HANDLE);
        std::wstring w;
        wchar_t c = 0;
        DWORD read = 0;

        while (true) {
            if (!ReadConsoleW(h, &c, 1, &read, nullptr) || read != 1) {
                break;
            }
            if (c == L'\r') {
                continue;
            }
            if (c == L'\n') {
                break;
            }
            w.push_back(c);
        }

        if (w.empty()) {
            out.clear();
            return false;
        }
        out = detail::toUtf8(w);
        return true;
    }

} // namespace console_io

// Чтобы в программе можно было писать просто readLineUtf8(line)
using console_io::readLineUtf8;
