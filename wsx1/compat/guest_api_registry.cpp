#include "guest_api_registry.hpp"
#include <utility>
namespace wsx::compat {
std::string GuestApiRegistry::key(const std::string& l,Ordinal o){return l+"#"+std::to_string(o);}
bool GuestApiRegistry::add(Export v){if(v.library.empty()||v.name.empty()||!v.ordinal||!v.handler)return false;return exports_.emplace(key(v.library,v.ordinal),std::move(v)).second;}
const Export* GuestApiRegistry::find(const std::string& l,Ordinal o)const noexcept{auto i=exports_.find(key(l,o));return i==exports_.end()?nullptr:&i->second;}
}