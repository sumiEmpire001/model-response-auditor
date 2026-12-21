#pragma once
#include <cstddef>
#include <stdexcept>
#include <string>
#include <vector>
namespace mra {
struct Rules { std::size_t min_chars=0, max_chars=static_cast<std::size_t>(-1); std::vector<std::string> required,banned; bool no_urls=false; };
struct Report { bool passed; std::size_t characters; std::vector<std::string> issues; };
inline std::string fold(const std::string& s){ std::string r=s; for(char& c:r) if(c>='A'&&c<='Z') c=static_cast<char>(c-'A'+'a'); return r; }
inline Report audit(const std::string& response,const Rules& rules){
 if(rules.max_chars<rules.min_chars) throw std::invalid_argument("invalid length bounds");
 for(const auto& t:rules.required) if(t.empty()) throw std::invalid_argument("empty required term");
 for(const auto& t:rules.banned) if(t.empty()) throw std::invalid_argument("empty banned term");
 Report r{true,response.size(),{}};
 if(response.size()<rules.min_chars) r.issues.push_back("too_short");
 if(response.size()>rules.max_chars) r.issues.push_back("too_long");
 const auto text=fold(response);
 for(const auto& t:rules.required) if(text.find(fold(t))==std::string::npos) r.issues.push_back("missing:"+t);
 for(const auto& t:rules.banned) if(text.find(fold(t))!=std::string::npos) r.issues.push_back("banned:"+t);
 if(rules.no_urls&&(text.find("http://")!=std::string::npos||text.find("https://")!=std::string::npos)) r.issues.push_back("url_present");
 r.passed=r.issues.empty(); return r;
}
}