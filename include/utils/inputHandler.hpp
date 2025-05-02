#ifndef INPUT_HANDLER_HPP
#define INPUT_HANDLER_HPP

#include <iostream>
#include <limits>
#include <exception>
#include <string>
#include <cctype>
using namespace std;


class InvalidIntegerInputException : public exception
{
public:
    const char *what() const throw() override
    {
        return "Invalid input: Expected a valid integer string.";
    }
};

class EmptyInputException : public exception
{
public:
    const char *what() const throw() override
    {
        return "Invalid input: Input cannot be empty.";
    }
};

class OutOfRangeInputException : public exception
{
public:
    const char *what() const throw() override
    {
        return "Invalid input: Number is out of allowed range.";
    }
};


// Fungsi mengecek apakah sebuah string berisi angka valid
inline bool isNumber(const string &s)
{
    if (s.empty())
        return false;
    size_t start = (s[0] == '-' || s[0] == '+') ? 1 : 0;
    for (size_t i = start; i < s.length(); ++i)
    {
        if (!isdigit(s[i]))
            return false;
    }
    return true;
}

// Fungsi membaca input string lalu mengubahnya menjadi integer valid
inline int getUserInputInt()
{
    string input;
    getline(cin >> ws, input);

    if (input.empty())
    {
        throw EmptyInputException();
    }
    if (!isNumber(input))
    {
        throw InvalidIntegerInputException();
    }

    try
    {
        return stoi(input);
    }
    catch (const exception &)
    {
        throw OutOfRangeInputException();
    }
}

#endif 
