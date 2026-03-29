#include "utils.h"
#include <cwchar>
#include <cstdlib>
#include <vector>
#include <stdexcept>
#include <cmath>
#include <cwctype>

namespace UTILS {

    int getWcharBufferLength(const wchar_t* buffer)
    {
        if (!buffer) return 0;
        int length = 0;
        while (buffer[length] != L'\0') length++;
        return length;
    }

    
    static double parseExpr(const wchar_t* exp, int len, int& i);

    static void skipSpaces(const wchar_t* exp, int len, int& i) {
        while (i < len && iswspace(exp[i])) i++;
    }

    
    static double parsePrimary(const wchar_t* exp, int len, int& i) {
        skipSpaces(exp, len, i);

        
        if (i < len && exp[i] == L'-') {
            i++;
            return -parsePrimary(exp, len, i);
        }

        
        if (i < len && exp[i] == L'+') {
            i++;
            return parsePrimary(exp, len, i);
        }

       
        if (i < len && exp[i] == L'(') {
            i++;
            double val = parseExpr(exp, len, i);
            skipSpaces(exp, len, i);
            if (i >= len || exp[i] != L')')
                throw std::runtime_error("Expected ')'");
            i++;
            return val;
        }

        
        auto matchFunc = [&](const wchar_t* name, int nameLen) -> bool {
            if (i + nameLen > len) return false;
            for (int k = 0; k < nameLen; k++)
                if (towlower(exp[i + k]) != name[k]) return false;
            
            int j = i + nameLen;
            while (j < len && iswspace(exp[j])) j++;
            return j < len && exp[j] == L'(';
            };

        if (matchFunc(L"sin", 3)) {
            i += 3;
            skipSpaces(exp, len, i);
            double arg = parsePrimary(exp, len, i);
            return std::sin(arg);
        }
        if (matchFunc(L"cos", 3)) {
            i += 3;
            skipSpaces(exp, len, i);
            double arg = parsePrimary(exp, len, i);
            return std::cos(arg);
        }
        if (matchFunc(L"tan", 3)) {
            i += 3;
            skipSpaces(exp, len, i);
            double arg = parsePrimary(exp, len, i);
            return std::tan(arg);
        }

        
        if (i < len && (iswdigit(exp[i]) || exp[i] == L'.')) {
            double num = 0;
            bool hasDigit = false;
            while (i < len && iswdigit(exp[i])) {
                num = num * 10 + (exp[i] - L'0');
                hasDigit = true;
                i++;
            }
            if (i < len && exp[i] == L'.') {
                i++;
                double frac = 0.1;
                while (i < len && iswdigit(exp[i])) {
                    num += (exp[i] - L'0') * frac;
                    frac *= 0.1;
                    hasDigit = true;
                    i++;
                }
            }
            if (!hasDigit)
                throw std::runtime_error("Expected number");
            return num;
        }

        throw std::runtime_error("Unexpected character in expression");
    }

    
    static double parseTerm(const wchar_t* exp, int len, int& i) {
        double result = parsePrimary(exp, len, i);
        while (true) {
            skipSpaces(exp, len, i);
            if (i >= len) break;
            wchar_t op = exp[i];
            if (op != L'*' && op != L'/') break;
            i++;
            double rhs = parsePrimary(exp, len, i);
            if (op == L'*') result *= rhs;
            else {
                if (rhs == 0.0) throw std::runtime_error("Division by zero");
                result /= rhs;
            }
        }
        return result;
    }

    
    static double parseExpr(const wchar_t* exp, int len, int& i) {
        double result = parseTerm(exp, len, i);
        while (true) {
            skipSpaces(exp, len, i);
            if (i >= len) break;
            wchar_t op = exp[i];
            if (op != L'+' && op != L'-') break;
            i++;
            double rhs = parseTerm(exp, len, i);
            if (op == L'+') result += rhs;
            else             result -= rhs;
        }
        return result;
    }

    int getResult(const wchar_t* exp) {
        int len = getWcharBufferLength(exp);
        int i = 0;
        double result = parseExpr(exp, len, i);
        skipSpaces(exp, len, i);
        if (i != len)
            throw std::runtime_error("Unexpected characters at end of expression");
        return static_cast<int>(std::round(result));
    }

    
    int parseNumber(const wchar_t* exp, int len, int& i) {
        int num = 0;
        bool hasDigit = false;
        while (i < len && exp[i] >= L'0' && exp[i] <= L'9') {
            num = num * 10 + (exp[i] - L'0');
            hasDigit = true;
            i++;
        }
        if (!hasDigit)
            throw std::runtime_error("Expected number");
        return num;
    }
}