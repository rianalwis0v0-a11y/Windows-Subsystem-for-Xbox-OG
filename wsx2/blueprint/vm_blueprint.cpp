#include "vm_blueprint.hpp"
#include <algorithm>
namespace wsx::blueprint {
Validation validate(const VmBlueprint& v) {
 if(v.version!=1)return{false,"unsupported blueprint version"};
 if(v.name.empty()||v.name.size()>48)return{false,"VM name must contain 1 to 48 characters"};
 for(unsigned char c:v.name)if(!((c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')||c=='-'||c=='_'))return{false,"VM name contains an unsupported character"};
 if(v.memory_mb<64||v.memory_mb>1024)return{false,"memory must be between 64 and 1024 MiB"};
 if(v.virtual_processors<1||v.virtual_processors>2)return{false,"virtual processor count must be 1 or 2"};
 if(v.guest_kernel.empty())return{false,"guest kernel path is required"};
 if(v.devices.empty())return{false,"at least one virtual device must be declared"};
 for(std::size_t i=0;i<v.devices.size();++i)if(std::find_if(v.devices.begin(),v.devices.begin()+i,[&](const Device& d){return d.kind==v.devices[i].kind;})!=v.devices.begin()+i)return{false,"duplicate virtual device declaration"};
 return{true,"blueprint valid"};
}
const char* device_name(DeviceKind k)noexcept{switch(k){case DeviceKind::XboxChipset:return"xbox-compatible-chipset";case DeviceKind::Nv2aGpu:return"nv2a";case DeviceKind::McpxAudio:return"mcpx-compatible-audio";case DeviceKind::IdeStorage:return"ide-storage";case DeviceKind::Ethernet:return"xbox-ethernet";}return"unknown";}
}