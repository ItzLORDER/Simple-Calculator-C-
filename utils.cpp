#include "utils.h"
#include <cwchar>
#include <cstdlib>
#include <vector>
#include <stdexcept>


namespace UTILS {
    int getWcharBufferLength(const wchar_t* buffer)
    {
        if (!buffer)
            return 0;

        int length = 0;
        while (buffer[length] != L'\0')
        {
            length++;
        }
        return length;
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

    int getResult(const wchar_t* exp) {
        int len = getWcharBufferLength(exp);
        int i = 0;


        std::vector<int>      nums;
        std::vector<wchar_t>   ops;

        nums.push_back(parseNumber(exp, len, i));

        while (i < len) {
            wchar_t op = exp[i++];
            int rhs = parseNumber(exp, len, i);

            if (op == L'*' || op == L'/') {
                
                int lhs = nums.back();
                nums.pop_back();
                if (op == L'*') nums.push_back(lhs * rhs);
                else            nums.push_back(lhs / rhs);
            }
            else {
                
                ops.push_back(op);
                nums.push_back(rhs);
            }
        }

        
        int result = nums[0];
        for (int j = 0; j < (int)ops.size(); j++) {
            if (ops[j] == L'+') result += nums[j + 1];
            else                 result -= nums[j + 1];
        }

        return result;
    }
}