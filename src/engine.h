#ifndef ENGINE
#define ENGINE
#include <string>
double calc(const std::string &s);
int precedence(char op);
double doOperation(double a, double b, char op);
#endif
