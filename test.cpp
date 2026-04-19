#include<iostream>
#include<io.h>
#include<fcntl.h>
#include<cwctype>
#include<algorithm>
#include<string>

std::wstring ruLang = L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";
size_t n = ruLang.size();

void atbash(std::wstring word)
{
    std::wstring new_word = L"";
    
    for(size_t i = 0; i < word.size(); ++i)
    {
        if(word[i] == L' ')
        {
            new_word += L' ';
            continue;
        }
        int idx = ruLang.find(word[i]);
        if(idx == std::wstring::npos)
        {
            new_word += word[i];
        }
        else{
            new_word += ruLang[n - idx - 1];
        }
        
    }

    std::wcout << new_word << '\n';
}











int main()
{
	setlocale(LC_ALL, "Russian");
	
	_setmode(_fileno(stdout), _O_U16TEXT);
	_setmode(_fileno(stdin), _O_U16TEXT);
	_setmode(_fileno(stderr), _O_U16TEXT);
	
	std::wstring word;


    std::wcout << L"Введите слово - ";
    std::getline(std::wcin, word);

    int a;

    std::wcout << L"Ввыберите алгоритм шифрования:\n1.Атбаш\nВыбор - ";
    std::wcin >> a;

    switch(a)
    {
        case 1:
        atbash(word);
        break;
    }
}