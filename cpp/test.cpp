#include "auditor.hpp"
#include <cassert>
#include <stdexcept>
int main(){
 mra::Rules x; x.min_chars=4; x.max_chars=30; x.required={"hello"}; x.banned={"secret"}; x.no_urls=true;
 auto a=mra::audit("Hello world",x); assert(a.passed);
 auto b=mra::audit("hello secret",x); assert(!b.passed && b.issues.size()==1);
 auto c=mra::audit("hello https://example.test",x); assert(!c.passed);
 bool bad=false; try{x.max_chars=2;mra::audit("x",x);}catch(const std::invalid_argument&){bad=true;} assert(bad);
}