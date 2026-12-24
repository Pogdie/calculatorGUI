#include "engine.h"
#include <cmath>
#include <stack>
#include <stdexcept>

double doOperation(double a, double b, char op) { // applies the operation
  switch (op) {
  case '+':
    return a + b;
  case '-':
    return a - b;
  case '/':
    return b != 0 ? a / b : throw std::runtime_error{"can't divide by 0"};
  case '*':
    return a * b;
  }
  return 0;
}

int precedence(char op) { // gives the precedence
  if (op == '+' || op == '-')
    return 1;
  if (op == '*' || op == '/')
    return 2;
  return 0;
}

double calc(const std::string &s) { // calculates the result
  std::stack<double> nums{};
  std::stack<char> ops{};
  for (int i{}; i < s.length(); ++i) {
    char c{s[i]};
    if (std::isdigit(c)) {
      double num{};
      while (i < s.length() && std::isdigit(s[i])) {
        num = num * 10 + (s[i] - '0');
        i++;
      }
      if (i < s.length() && s[i] == '.') {
        ++i;
        for (int decimalCounter{1}; i < s.length() && std::isdigit(s[i]);
             ++decimalCounter) {
          num = num + (s[i] - '0') / std::pow(10.0, decimalCounter);
          ++i;
        }
      }
      nums.push(num);
      --i;
    } else if (c == '(') {
      ops.push(c);
    } else if (c == ')') {
      while (ops.top() != '(') {
        double b{nums.top()};
        nums.pop();
        double a{nums.top()};
        nums.pop();
        nums.push(doOperation(a, b, ops.top()));
        ops.pop();
      }
      ops.pop();
    } else {
      while (!ops.empty() && precedence(ops.top()) >= precedence(c)) {
        double b{nums.top()};
        nums.pop();
        double a{nums.top()};
        nums.pop();
        nums.push(doOperation(a, b, ops.top()));
        ops.pop();
      }
      ops.push(c);
    }
  }
  while (!ops.empty() && nums.size() >= 2) {
    double b{nums.top()};
    nums.pop();
    double a{nums.top()};
    nums.pop();
    nums.push(doOperation(a, b, ops.top()));
    ops.pop();
  }
  if (nums.empty()) {
    throw std::runtime_error{"no values"};
  }
  return nums.top();
}
