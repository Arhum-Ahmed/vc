#ifndef __MEM_RUBY_STRUCTURES_VICTIMCACHE_HH__
#define __MEM_RUBY_STRUCTURES_VICTIMCACHE_HH__

#include "mem/ruby/common/DataBlock.hh"
#include "sim/sim_object.hh"
#include <unordered_map>
#include <list>

namespace gem5
{

struct VictimCacheParams;

namespace ruby
{

class VictimCache : public SimObject
{
  public:
    typedef VictimCacheParams Params;
    
    VictimCache();
    VictimCache(const Params &p);
    
    bool isTagPresent(Addr addr) const;
    void allocate(Addr addr, const DataBlock &data);
    void deallocate(Addr addr);
    DataBlock getData(Addr addr);  // Changed to non-const for LRU update
    
  private:
    void updateLRU(Addr addr);  // Helper to move to front
    
    struct VCEntry {
        DataBlock data;
        std::list<Addr>::iterator lru_iter;  // Iterator to position in LRU list
    };
    
    std::unordered_map<Addr, VCEntry> entries;
    std::list<Addr> lru_list;  // Front = MRU, Back = LRU
    int m_size;
};

} // namespace ruby
} // namespace gem5

#endif
