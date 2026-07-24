#pragma once
#include <cstddef>
#include <cstdint>
#include <memory>
#include <shared_mutex>
#include <string>
#include <unordered_map>
#include <vector>
#include "search/lru_cache.hpp"
#include "search/product.hpp"
namespace search {
class AutocompleteIndex {
public:
 explicit AutocompleteIndex(std::size_t cache_capacity=256,std::size_t candidates_per_node=32);
 void insert(Product product);
 bool increment_frequency(std::uint64_t product_id,std::uint64_t amount=1);
 std::vector<Product> search(const std::string& prefix,std::size_t limit=10);
 std::size_t product_count() const;
 std::size_t approximate_memory_bytes() const;
 static std::string normalise(std::string value);
private:
 struct TrieNode { std::unordered_map<char,std::unique_ptr<TrieNode>> children; std::vector<std::uint64_t> candidate_ids; };
 void update_node_candidates(TrieNode& node,std::uint64_t id);
 void rebuild_path(const std::string& name,std::uint64_t id);
 std::vector<Product> rank(const std::vector<std::uint64_t>& ids,std::size_t limit) const;
 mutable std::shared_mutex mutex_;
 TrieNode root_;
 std::unordered_map<std::uint64_t,Product> products_;
 LruCache cache_;
 std::size_t candidates_per_node_;
};
}
