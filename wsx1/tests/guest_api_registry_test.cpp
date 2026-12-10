#include "../compat/guest_api_registry.hpp"
#include <cassert>
namespace{void handler(){}}
int main(){wsx::compat::GuestApiRegistry r;assert(r.add({"XAPI",1,"XInitDevices",&handler}));assert(r.size()==1);assert(r.find("XAPI",1));assert(!r.find("XAPI",2));assert(!r.add({"XAPI",1,"Duplicate",&handler}));assert(!r.add({"XAPI",2,"NoHandler",nullptr}));}