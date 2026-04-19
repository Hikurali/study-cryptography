#include<iostream>
#include<io.h>
#include<fcntl.h>
#include<algorithm>
#include<string>
#include<cwctype>
#include<vector>

std::wstring ruLang = L"АБВГДЕЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";
size_t n = ruLang.size();

void atbash(std::wstring word)
{
    //encrypt
    std::wstring new_word;

    for(size_t i = 0; i < word.size(); ++i)
    {
        size_t idx = ruLang.find(word[i]);
        
        if(idx == std::wstring::npos)
        {
            new_word += word[i];
        }
        else new_word += ruLang[n - idx - 1];
    }

    std::wcout << new_word << '\n';

    //decrypt

    std::wstring new_word2;
    
    for(size_t i = 0; i < new_word.size(); ++i)
    {
        size_t idx = ruLang.find(new_word[i]);

        if(idx == std::wstring::npos)
        {
            new_word2 += new_word[i];
        }
        else new_word2 += ruLang[n - idx - 1];
    }

    std::wcout << L"\nДешифрованный - " << new_word2 << L"\n";
}


void cezar(std::wstring word)
{
    //encrypt
    std::wstring new_word;

    for(size_t i = 0; i < word.size(); ++i)
    {
        size_t idx = ruLang.find(word[i]);

        if(idx == std::wstring::npos)
        {
            new_word += word[i];
        }
        else new_word += ruLang[(idx + 3) % n];
    }

    std::wcout << new_word << L'\n';
    //decrypt
    std::wstring new_word2;

    for(size_t i = 0; i < new_word.size(); ++i)
    {
        size_t idx = ruLang.find(new_word[i]);

        if(idx == std::wstring::npos)
        {
            new_word2 += new_word[i];
        }
        else new_word2 += ruLang[(idx - 3) % n];
    }

    std::wcout << L"\nДешифрованный - " << new_word2 << L"\n";
}

void polybiy(std::wstring word)
{
    //encrypt
    std::vector<std::vector<wchar_t>> square(6, std::vector<wchar_t>(6, L' '));

    std::wstring new_word;

    int count = 0;
    for(size_t i = 0; i < 6; ++i)
    {
        for(size_t j = 0; j < 6; ++j)
        {
            square[i][j] = ruLang[count];
            ++count;
        }
    }


    for(size_t k = 0; k < word.size(); ++k)
    {
        bool find = 0;

        for(int i = 0; i < 6 && !find; ++i)
        {
            for(int j = 0; j < 6; ++j)
            {
                if(square[i][j] == word[k])
                {
                    new_word += std::to_wstring(i + 1);
                    new_word += std::to_wstring(j + 1);
                    new_word += L' ';
                    find = true;
                    break;
                }
            }
        }
    }


    new_word.erase(
        std::remove_if(new_word.begin(), new_word.end(),
                        [](wchar_t wh) {return std::iswspace(wh);}),
        new_word.end());
    std::wcout << new_word << L'\n';
    
    //decrypt
    std::wstring new_word2;

    for (size_t i = 0; i < new_word.size(); i += 2)
    {
        int idx1 = new_word[i] - L'0';
        int idx2 = new_word[i + 1] - L'0';

        new_word2 += square[idx1 - 1][idx2 - 1];
    }

    std::wcout << L"\nДешифрование - " << new_word2 << L"\n";
    
}

int main()
{
    setlocale(LC_ALL, "Russian");

    _setmode(_fileno(stdout), _O_U16TEXT);
    _setmode(_fileno(stdin), _O_U16TEXT);
    _setmode(_fileno(stderr), _O_U16TEXT);

    std::wstring word;
    std::wcout << L"Введите слово или фразу для шифрования - ";

    std::getline(std::wcin, word);
    for(wchar_t& c : word) c = std::towupper(c);

    int a;
    std::wcout << L"Выберите алгоритм шифрования\n1.Атбаш\n2.Цезарь\n3.Квадрат Палибия\nВыбор - ";
    std::wcin >> a;

    switch(a)
    {
        case 1:
            atbash(word);
            break;
        case 2:
            cezar(word);
            break;
        case 3:
            polybiy(word);
            break;
        default:
            std::wcout << L"Такого варианта нет";
            main();
    }
    
}