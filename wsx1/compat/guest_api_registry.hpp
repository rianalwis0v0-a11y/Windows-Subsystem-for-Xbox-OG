#pragma once
#include <cstdint>
#include <string>
#include <unordered_map>
namespace wsx::compat {
using Ordinal=std::uint16_t;using HostHandler=void(*)();
struct Export{std::string library;Ordinal ordinal{};std::string name;HostHandler handler{};};
// WSX-owned Xbox export metadata; not an XBE loader or implemented Xbox API.
class GuestApiRegistry{public:bool add(Export);const Export* find(const std::string&,Ordinal)const noexcept;std::size_t size()const noexcept{return exports_.size();}private:static std::string key(const std::string&,Ordinal);std::unordered_map<std::string,Export> exports_;};
}