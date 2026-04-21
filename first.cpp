#include<iostream>
#include<fcntl.h>
#include<io.h>
#include<cwctype>
#include<cstdint>
#include<string>
#include<vector>
#include<sstream>
#include<iomanip>

std::wstring ruLang = L"АБВГДЕЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";
size_t n = ruLang.size();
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

std::vector<std::vector<wchar_t>> do_table(std::vector<std::vector<wchar_t>> &table)
{

    for(size_t i = 0; i < n; ++i)
    {
        for(size_t j = 0; j < n; ++j)
        {
            table[i][j] = ruLang[(i + j) % n];
        }
    }

    return table;
}

void tritemiy(std::wstring word, std::vector<std::vector<wchar_t>> &table)
{
    //encrypt
    std::wstring new_word;

    for(size_t i = 0; i < word.size(); ++i)
    {
        
        int idx1 = ruLang.find(word[i]);

        new_word += table[idx1][i];
    }

    std::wcout << new_word << L'\n';

    //decrypt

    std::wstring new_word2;

    for(size_t i = 0; i < new_word.size(); ++i)
    {
        bool find = 0;
        for(size_t j = 0; j < ruLang.size() && !find; ++j)
        {
            if(table[i][j] == new_word[i])
            {
                new_word2 += ruLang[j];
                find = true;
                break;
            }
        }
    }

    std::wcout << L"\nДешифрованный - " << new_word2 << L"\n";
}

void belazo(std::wstring word, std::vector<std::vector<wchar_t>> &table)
{
    std::wstring key;

    //ключ и его форматирование 
    std::wcout << L"Введите ключ: ";
    std::wcin >> key;
    for(wchar_t &c : key) c = std::towupper(c);

    //корректная таблица для шифра белазо
    std::vector<std::vector<wchar_t>> table_for_belazo(key.size() + 1, std::vector<wchar_t>(n));
    for(size_t i = 0; i < key.size() + 1; ++i)
    {
        for(size_t j = 0; j < n; ++j)
        {
            if(i == 0)
            {
                table_for_belazo[i][j] = table[i][j];
                continue;
            }

            wchar_t letter = key[i - 1];
            int idx = ruLang.find(letter);

            table_for_belazo[i][j] = table[idx][j]; 
        }
    }

    //изменение ключа
    std::wstring new_key;
    for(size_t i = 0; i < word.size(); ++i)
    {
        new_key += key[i % key.size()];
    }

    std::wstring new_word;
    for(size_t i = 0; i < word.size(); ++i)
    {
        int idx1 = ruLang.find(word[i]);
        int idx2 = i % key.size() + 1;

        new_word += table_for_belazo[idx2][idx1];
    }

    std::wcout << L"Шифр - " << new_word << L'\n';
}

void vizhener(std::wstring word, std::vector<std::vector<wchar_t>> &table)
{
    wchar_t letter;
    std::wcout << L"Введите секретную букву - ";
    std::wcin >> letter;
    letter = std::towupper(letter);

    //1. шифр с самоключом
    std::wstring key_with_letter;
    for(size_t i = 0; i < word.size(); ++i)
    {
        if(i == 0)
        {
            key_with_letter += letter;
            continue;
        }
        key_with_letter += word[i - 1];
    }

    std::vector<std::vector<wchar_t>> table_for_vizhener1(word.size() + 1, std::vector<wchar_t>(n));
    for(size_t i = 0; i <= word.size(); ++i)
    {
        for(size_t j = 0; j < n; ++j)
        {
            if(i == 0)
            {
                table_for_vizhener1[i][j] = ruLang[j];
                continue;
            }

            int idx = ruLang.find(key_with_letter[i - 1]);

            table_for_vizhener1[i][j] = table[idx][j];
        }
    }

    std::wstring new_word_1;
    for(size_t i = 0; i < word.size(); ++i)
    {
        int idx1 = ruLang.find(word[i]);
        
        new_word_1 += table_for_vizhener1[i + 1][idx1];
    }
    std::wcout << new_word_1;

    //2 самоключ по шифртексту

    //шифртекст
    std::wstring key_2;
    key_2 += letter;
    for(size_t i = 0; i < word.size() - 1; ++i)
    {
        int idx1 = ruLang.find(word[i]);
        int idx2 = ruLang.find(key_2[i]);

        key_2 += table[idx2][idx1];

    }
   
    //таблица 2.0
    std::vector<std::vector<wchar_t>> table_for_vizhener2(word.size() + 1, std::vector<wchar_t>(n));
    for(size_t i = 0; i <= word.size(); ++i)
    {
        for(size_t j = 0; j < n; ++j)
        {
            if(i == 0)
            {
                table_for_vizhener2[i][j] = ruLang[j];
                continue;
            }

            int idx = ruLang.find(key_2[i - 1]);

            table_for_vizhener2[i][j] = table[idx][j];
        }
    }

    std::wstring new_word_2;
    for(size_t i = 0; i < word.size(); ++i)
    {
        int idx = ruLang.find(word[i]);

        new_word_2 += table_for_vizhener2[i + 1][idx];
    }

    std::wcout << L'\n' << new_word_2;
}

std::wstring wstring_to_hex(std::wstring& word)
{
    std::wstringstream wss;

    for(wchar_t ch : word)
    {
        wss << std::hex
            << std::setw(4) //для каждой буквы hex 4 бита
            << std::setfill(L'0')
            << static_cast<unsigned int>(ch);
    }
    return wss.str();
}

int hex_char_to_int(wchar_t ch)
{
    if(ch >= L'0' && ch <= L'9') return ch - L'0';
    if(ch >= L'a' && ch <= L'f') return ch - L'a' + 10;
    if(ch >= L'A' && ch <= L'F') return ch - L'A' + 10;

    return 0;
}

wchar_t int_to_hex_char(int value)
{
    if(value < 10) return L'0' + value;
    return L'A' + (value - 10);
}

std::uint32_t hex_block_to_uint32(const std::wstring& block)
{
    std::uint32_t value = 0;

    for(wchar_t ch : block)
    {
        value <<= 4;
        value |= static_cast<std::uint32_t>(hex_char_to_int(ch));
    }

    return value;
}

std::wstring uint32_to_hex_block(std::uint32_t value)
{
    std::wstring block(8, L'0');

    for(int i = 7; i >= 0; --i)
    {
        block[i] = int_to_hex_char(value & 0xF);
        value >>= 4;
    }

    return block;
}

void MAGMA(std::wstring word)
{
    std::vector<std::wstring> arr_block;

    std::wstring word_to_hex;
    word_to_hex = wstring_to_hex(word);
    
   for(size_t i = 0; i < word_to_hex.size(); i += 8)
   {
       std::wstring block = word_to_hex.substr(i, 8);
       while(block.size() < 8) block += L'0';

       arr_block.emplace_back(block);
   }

   std::wstring itog;
   
   for(size_t i = 0; i < arr_block.size(); ++i)
   {
        std::wstring medium_res = L"";
        for(size_t j = 0; j < 8; ++j)
        {
            int idx = hex_char_to_int(arr_block[i][j]);
            int value_after_s = S[j + 1][idx];

            medium_res += int_to_hex_char(value_after_s);
        }

        std::uint32_t shifted_block = hex_block_to_uint32(medium_res);
        shifted_block = (shifted_block << 11) | (shifted_block >> (32 - 11));

        itog += uint32_to_hex_block(shifted_block);
   }

   std::wcout << itog; 
   /*for(int i = 0; i < arr_block.size(); ++i)
   {
        for(int j = 0; j < 8; ++j)
        {
            std::wcout << arr_block[i][j];
        }
        std::wcout << '\n';
   }
   */
}


int main()
{

    std::vector<std::vector<wchar_t>> table(n, std::vector<wchar_t>(n));
    do_table(table);
    
    setlocale(LC_ALL, "Russian");

    _setmode(_fileno(stdout), _O_U16TEXT);
    _setmode(_fileno(stdin), _O_U16TEXT);
    _setmode(_fileno(stderr), _O_U16TEXT);

    std::wstring word;

    std::wcout << L"Введите слово - ";
    getline(std::wcin, word);
    
    for(wchar_t &c : word) c = std::towupper(c);

    std::wcout << L"\nВыберите алгоритм шифрования\n1.Шифр Тритемия\n2.Шифр Белазо\n3.Шифр Вижинера\n4.Шифр МАГМА\nВыбор - ";

    int a; 
    std::wcin >> a;
    
    
    switch(a)
    {
        case 1:
            tritemiy(word, table);
            break;
        case 2:
            belazo(word, table);
            break;
        case 3:
            vizhener(word, table);
            break;
        case 4:
            MAGMA(word);
            break;
        default:
            std::wcout << L"Такого выбора нет\n";
            main();
    }
    
}
