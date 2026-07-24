#include "search/lru_cache.hpp"
#include <stdexcept>
#include <utility>
namespace search {
LruCache::LruCache(std::size_t capacity):capacity_(capacity){if(capacity_==0)throw std::invalid_argument("cache capacity must be positive");}
std::optional<std::vector<Product>> LruCache::get(const std::string& key){auto it=index_.find(key);if(it==index_.end())return std::nullopt;entries_.splice(entries_.begin(),entries_,it->second);return it->second->second;}
void LruCache::put(std::string key,std::vector<Product> value){if(auto it=index_.find(key);it!=index_.end()){it->second->second=std::move(value);entries_.splice(entries_.begin(),entries_,it->second);return;}entries_.emplace_front(std::move(key),std::move(value));index_[entries_.front().first]=entries_.begin();if(entries_.size()>capacity_){index_.erase(entries_.back().first);entries_.pop_back();}}
void LruCache::clear(){index_.clear();entries_.clear();}
std::size_t LruCache::size()const noexcept{return entries_.size();}
}
