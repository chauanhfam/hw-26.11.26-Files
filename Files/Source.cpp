#include <iostream>
#include <fstream>
using namespace std;

int main()
{
    char path[260];

    cout << "Enter file path: ";
    cin.getline(path, 260);
    ifstream file(path);
    if (!file.is_open())
    {
        cout << "Error: Cannot open file!" << endl;
        return 1;
    }

    char symbol;
    bool insideTag = false;
    bool isValid = true;
    int line = 1;
    int column = 0;

    while (file.get(symbol))
    {
        column++;

        if (symbol == '\n')
        {
            line++;
            column = 0;
        }

        if (symbol == '<')
        {
            if (insideTag)
            {
                cout << "Error: Another '<' before closing '>'!" << endl;
                cout << "Line: " << line << ", column: " << column << endl;
                isValid = false;
                break;
            }

            insideTag = true;
        }
        else if (symbol == '>')
        {
            if (!insideTag)
            {
                cout << "Error: '>' without opening '<'!" << endl;
                cout << "Line: " << line << ", column: " << column << endl;
                isValid = false;
                break;
            }

            insideTag = false;
        }
    }

    if (insideTag && isValid)
    {
        cout << "Error: Tag was not closed with '>'!"  << endl;

        isValid = false;
    }
    file.close();

    if (isValid)
    {
        cout << "HTML file is valid!" << endl;
    }
    else
    {
        cout << "HTML file is invalid!" << endl;
    }

    return 0;
}