#include<iostream>
#include<fcntl.h>
#include<io.h>
#include<cwctype>
#include<string>
#include<vector>
#include<sstream>
#include<iomanip>

std::wstring ruLang = L"АБВГДЕЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";
size_t n = ruLang.size();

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

void MAGMA(std::wstring word)
{
    std::vector<std::wstring> arr_block;

    std::wstring word_to_hex;
    word_to_hex = wstring_to_hex(word);
    
   for(size_t i = 0; i < word_to_hex.size(); i += 8)
   {
       std::wstring block = word_to_hex.substr(i, 8);

       arr_block.emplace_back(block);
   }

   for(int i = 0; i < arr_block.size(); ++i)
   {
        for(int j = 0; j < 8; ++j)
        {
            std::wcout << arr_block[i][j];
        }
        std::wcout << '\n';
   }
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

    std::wcout << L"\nВыберите алгоритм шифрования\n1.Шифр Тритемия\n2.Шифр Белазо\n3.Шифр Вижинера\nВыбор - ";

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