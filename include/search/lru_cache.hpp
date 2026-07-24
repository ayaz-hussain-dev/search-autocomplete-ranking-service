#pragma once
#include <cstddef>
#include <list>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>
#include "search/product.hpp"
namespace search {
class LruCache {
public:
 explicit LruCache(std::size_t capacity);
 std::optional<std::vector<Product>> get(const std::string& key);
 void put(std::string key,std::vector<Product> value);
 void clear();
 std::size_t size() const noexcept;
private:
 using Entry=std::pair<std::string,std::vector<Product>>;
 std::size_t capacity_;
 std::list<Entry> entries_;
 std::unordered_map<std::string,std::list<Entry>::iterator> index_;
};
}
