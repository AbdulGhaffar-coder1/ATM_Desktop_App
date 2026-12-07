#include "Transaction.h"
#include <sstream>
using namespace std;

Transaction::Transaction(string t, double amt, string d, string n)
    : type(t), amount(amt), date(d), note(n) {}

string Transaction::getType() const  { return type; }
double Transaction::getAmount() const { return amount; }
string Transaction::getDate() const  { return date; }
string Transaction::getNote() const  { return note; }

string Transaction::toString() const {
    ostringstream oss;
    oss << type << " | " << amount << " | " << date;
    if (!note.empty()) oss << " | " << note;
    return oss.str();
}