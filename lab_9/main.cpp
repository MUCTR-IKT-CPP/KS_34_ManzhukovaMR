#include <iostream>
#include <list>
#include <string>
#include <algorithm>
#include <random>
#include <ctime>

using namespace std;

int main()
{
    mt19937 gen(static_cast<unsigned int>(time(0)));
    uniform_int_distribution<int> length_dist(3, 7);
    uniform_int_distribution<int> char_dist(0, 4);

    auto generate_string = [&]()
    {
        string str;
        int length = length_dist(gen);

        for (int i = 0; i < length; i++)
        {
            str += static_cast<char>('a' + char_dist(gen));
        }

        return str;
    };


    list<string> words;
    generate_n(back_inserter(words), 15, generate_string);

    cout << "Initial list:" << endl;
    for (const auto &word : words)
    {
        cout << word << " ";
    }
    cout << endl << endl;




    transform(words.begin(), words.end(), words.begin(),
              [](string word)
              {
                  word[0] = static_cast<char>(toupper(static_cast<unsigned char>(word[0])));
                  return word;
              });

    cout << "After transform (first letter uppercase):" << endl;
    for (const auto &word : words)
    {
        cout << word << " ";
    }
    cout << endl << endl;



    words.remove_if([](const string &word)
                    { return word.length() < 5; });

    cout << "After remove_if (length >= 5):" << endl;
    for (const auto &word : words)
    {
        cout << word << " ";
    }
    cout << endl << endl;



    vector<string> temp(words.begin(), words.end());

    stable_sort(temp.begin(), temp.end());

    words.assign(temp.begin(), temp.end());

    cout << "After stable_sort:" << endl;
    for (const auto &word : words)
    {
        cout << word << " ";
    }
    cout << endl << endl;



    char char_to_remove = 'b';

    auto remove_char = [char_to_remove](string word)
    {
        word.erase(
            remove(word.begin(), word.end(), char_to_remove),
            word.end());

        return word;
    };



    transform(words.begin(), words.end(), words.begin(), remove_char);

    cout << "After removing character 'b':" << endl;
    for (const auto &word : words)
    {
        cout << word << " ";
    }
    cout << endl << endl;




    auto it = words.begin();

    generate_n(it, min(5, (int)words.size()), generate_string);

    cout << "After regenerating first 5 elements:" << endl;
    for (const auto &word : words)
    {
        cout << word << " ";
    }
    cout << endl;

    return 0;
}
