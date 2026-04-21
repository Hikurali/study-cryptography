#include<iostream>
#include<fcntl.h>
#include<io.h>
#include<cstdint>
#include<string>
#include<vector>
#include<clocale>
#include<utility>
#include<cwctype>
#include<algorithm>

int S[9][16] = {
    // заголовок (индексы)
    {0x0, 0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0x8, 0x9, 0xA, 0xB, 0xC, 0xD, 0xE, 0xF},

    // S-блоки
    {0xC,4,6,2,0xA,5,0xB,9,0xE,8,0xD,7,0,3,0xF,1},
    {6,8,2,3,9,0xA,5,0xC,1,0xE,4,7,0xB,0xD,0,0xF},
    {0xB,3,5,8,2,0xF,0xA,0xD,0xE,1,7,4,0xC,9,6,0},
    {0xC,8,2,1,0xD,4,0xF,6,7,0,0xA,5,3,0xE,9,0xB},
    {7,0xF,5,0xA,8,1,6,0xD,0,9,3,0xE,0xB,4,2,0xC},
    {5,0xD,0xF,6,9,2,0xC,0xA,0xB,7,8,1,4,3,0xE,0},
    {8,0xE,2,5,6,9,1,0xC,0xF,4,0xB,0,0xD,0xA,3,7},
    {1,7,0xE,0xD,0,5,8,3,4,0xF,0xA,6,9,0xC,0xB,2}
};

std::wstring magma_key_hex = L"FFEEDDCCBBAA99887766554433221100F0F1F2F3F4F5F6F7F8F9FAFBFCFDFEFF";

wchar_t int_to_hex_char(int value)
{
    if(value < 10) return L'0' + value;
    return L'A' + (value - 10);
}

int hex_char_to_int(wchar_t ch)
{
    ch = std::towupper(ch);

    if(ch >= L'0' && ch <= L'9') return ch - L'0';
    if(ch >= L'A' && ch <= L'F') return ch - L'A' + 10;

    return 0;
}

std::wstring normalize_hex_string(const std::wstring& text)
{
    std::wstring normalized;

    for(wchar_t ch : text)
    {
        if(std::iswxdigit(ch)) normalized += std::towupper(ch);
    }

    return normalized;
}

std::vector<std::uint8_t> wstring_to_utf16_bytes(const std::wstring& word)
{
    std::vector<std::uint8_t> bytes;
    bytes.reserve(word.size() * 2);

    for(wchar_t ch : word)
    {
        std::uint16_t value = static_cast<std::uint16_t>(ch);

        bytes.emplace_back(static_cast<std::uint8_t>(value & 0x00FF));
        bytes.emplace_back(static_cast<std::uint8_t>((value >> 8) & 0x00FF));
    }

    return bytes;
}

std::wstring utf16_bytes_to_wstring(const std::vector<std::uint8_t>& bytes)
{
    std::wstring word;

    for(size_t i = 0; i + 1 < bytes.size(); i += 2)
    {
        std::uint16_t value = static_cast<std::uint16_t>(bytes[i]);
        value |= static_cast<std::uint16_t>(bytes[i + 1]) << 8;

        word += static_cast<wchar_t>(value);
    }

    return word;
}

std::vector<std::uint8_t> hex_string_to_bytes(const std::wstring& hex_string)
{
    std::vector<std::uint8_t> bytes;
    bytes.reserve(hex_string.size() / 2);

    for(size_t i = 0; i + 1 < hex_string.size(); i += 2)
    {
        int hi = hex_char_to_int(hex_string[i]);
        int lo = hex_char_to_int(hex_string[i + 1]);

        bytes.emplace_back(static_cast<std::uint8_t>((hi << 4) | lo));
    }

    return bytes;
}

std::wstring bytes_to_hex_string(const std::vector<std::uint8_t>& bytes)
{
    std::wstring hex_string;
    hex_string.reserve(bytes.size() * 2);

    for(std::uint8_t byte : bytes)
    {
        hex_string += int_to_hex_char((byte >> 4) & 0x0F);
        hex_string += int_to_hex_char(byte & 0x0F);
    }

    return hex_string;
}

std::uint32_t bytes_to_uint32(const std::vector<std::uint8_t>& bytes, size_t pos)
{
    std::uint32_t value = 0;

    value |= static_cast<std::uint32_t>(bytes[pos]) << 24;
    value |= static_cast<std::uint32_t>(bytes[pos + 1]) << 16;
    value |= static_cast<std::uint32_t>(bytes[pos + 2]) << 8;
    value |= static_cast<std::uint32_t>(bytes[pos + 3]);

    return value;
}

void uint32_to_bytes(std::uint32_t value, std::vector<std::uint8_t>& bytes)
{
    bytes.emplace_back(static_cast<std::uint8_t>((value >> 24) & 0xFF));
    bytes.emplace_back(static_cast<std::uint8_t>((value >> 16) & 0xFF));
    bytes.emplace_back(static_cast<std::uint8_t>((value >> 8) & 0xFF));
    bytes.emplace_back(static_cast<std::uint8_t>(value & 0xFF));
}

std::uint32_t magma_t(std::uint32_t value)
{
    std::uint32_t res = 0;

    for(size_t i = 0; i < 8; ++i)
    {
        int shift = static_cast<int>(i) * 4;
        int current_tetrad = (value >> shift) & 0x0F;
        int tetrad_after_s = S[i + 1][current_tetrad];

        res |= static_cast<std::uint32_t>(tetrad_after_s) << shift;
    }

    return res;
}

std::uint32_t magma_g(std::uint32_t right, std::uint32_t key)
{
    std::uint32_t sum = right + key;
    std::uint32_t after_s = magma_t(sum);

    return (after_s << 11) | (after_s >> (32 - 11));
}

std::vector<std::uint32_t> get_round_keys(const std::vector<std::uint8_t>& key_bytes)
{
    std::vector<std::uint32_t> basic_keys(8);
    std::vector<std::uint32_t> round_keys(32);

    for(size_t i = 0; i < 8; ++i)
    {
        basic_keys[i] = bytes_to_uint32(key_bytes, i * 4);
    }

    for(size_t i = 0; i < 24; ++i)
    {
        round_keys[i] = basic_keys[i % 8];
    }

    for(size_t i = 24; i < 32; ++i)
    {
        round_keys[i] = basic_keys[7 - (i - 24)];
    }

    return round_keys;
}

std::vector<std::uint32_t> get_decrypt_round_keys(const std::vector<std::uint32_t>& encrypt_round_keys)
{
    std::vector<std::uint32_t> decrypt_round_keys = encrypt_round_keys;
    std::reverse(decrypt_round_keys.begin(), decrypt_round_keys.end());
    return decrypt_round_keys;
}

void magma_process_block(std::uint32_t &left, std::uint32_t &right, const std::vector<std::uint32_t>& round_keys)
{
    for(size_t i = 0; i < 32; ++i)
    {
        std::uint32_t temp = right;
        right = left ^ magma_g(right, round_keys[i]);
        left = temp;
    }

    std::swap(left, right);
}

std::vector<std::uint8_t> magma_process_bytes(std::vector<std::uint8_t> bytes, const std::vector<std::uint32_t>& round_keys)
{
    while(bytes.size() % 8 != 0) bytes.emplace_back(0);

    std::vector<std::uint8_t> res;
    res.reserve(bytes.size());

    for(size_t i = 0; i < bytes.size(); i += 8)
    {
        std::uint32_t left = bytes_to_uint32(bytes, i);
        std::uint32_t right = bytes_to_uint32(bytes, i + 4);

        magma_process_block(left, right, round_keys);

        uint32_to_bytes(left, res);
        uint32_to_bytes(right, res);
    }

    return res;
}

std::wstring block_to_hex_string(const std::vector<std::uint8_t>& bytes, size_t pos)
{
    std::vector<std::uint8_t> block(bytes.begin() + pos, bytes.begin() + pos + 8);
    return bytes_to_hex_string(block);
}

void print_blocks(const std::wstring& title, const std::wstring& prefix, const std::vector<std::uint8_t>& bytes)
{
    std::vector<std::uint8_t> padded_bytes = bytes;
    while(padded_bytes.size() % 8 != 0) padded_bytes.emplace_back(0);

    std::wcout << title << L'\n';

    for(size_t i = 0; i < padded_bytes.size(); i += 8)
    {
        std::wcout << prefix << (i / 8 + 1) << L" = " << block_to_hex_string(padded_bytes, i) << L'\n';
    }
}

void MAGMA(std::wstring plaintext_hex)
{
    plaintext_hex = normalize_hex_string(plaintext_hex);

    if(plaintext_hex.empty())
    {
        std::wcout << L"Открытый текст не введен.\n";
        return;
    }

    if(plaintext_hex.size() % 2 != 0)
    {
        plaintext_hex = L"0" + plaintext_hex;
        std::wcout << L"Открытый текст дополнен слева нулем до четного числа hex-символов.\n";
    }

    std::vector<std::uint8_t> source_bytes = hex_string_to_bytes(plaintext_hex);
    std::vector<std::uint8_t> key_bytes = hex_string_to_bytes(magma_key_hex);

    if(key_bytes.size() < 32)
    {
        while(key_bytes.size() < 32) key_bytes.emplace_back(0);
        std::wcout << L"Ключ дополнен нулями до 32 байт.\n";
    }
    else if(key_bytes.size() > 32)
    {
        key_bytes.resize(32);
        std::wcout << L"Ключ обрезан до 32 байт.\n";
    }

    std::vector<std::uint32_t> encrypt_round_keys = get_round_keys(key_bytes);
    std::vector<std::uint8_t> encrypted_bytes = magma_process_bytes(source_bytes, encrypt_round_keys);
    std::vector<std::uint32_t> decrypt_round_keys = get_decrypt_round_keys(encrypt_round_keys);
    std::vector<std::uint8_t> decrypted_bytes = magma_process_bytes(encrypted_bytes, decrypt_round_keys);
    decrypted_bytes.resize(source_bytes.size());

    std::wcout << L"Ключ K = " << magma_key_hex << L"\n\n";
    std::wcout << L"Открытый текст P = " << plaintext_hex << L'\n';
    std::wcout << L"Шифртекст C = " << bytes_to_hex_string(encrypted_bytes) << L'\n';
    std::wcout << L"Расшифрованный текст P' = " << bytes_to_hex_string(decrypted_bytes) << L'\n';
}

int main()
{
    setlocale(LC_ALL, "Russian");

    _setmode(_fileno(stdout), _O_U16TEXT);
    _setmode(_fileno(stderr), _O_U16TEXT);

    std::string plaintext_hex_ascii;
    std::wcout << L"Введите открытый текст в HEX - ";
    std::getline(std::cin, plaintext_hex_ascii);

    MAGMA(std::wstring(plaintext_hex_ascii.begin(), plaintext_hex_ascii.end()));

    return 0;
}
