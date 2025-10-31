#include "mem/ruby/structures/VictimCache.hh"
#include "params/VictimCache.hh"
#include "base/types.hh"

namespace gem5
{
namespace ruby
{

VictimCache::VictimCache()
    : SimObject(SimObjectParams()), m_size(4)
{
    warn("VictimCache: Default constructor called (m_size=4)\n");
}

VictimCache::VictimCache(const Params &p)
    : SimObject(p), m_size(p.size)
{
    warn("VictimCache: Params constructor called (m_size=%d)\n", m_size);
}

void
VictimCache::updateLRU(Addr addr)
{
    auto it = entries.find(addr);
    if (it != entries.end()) {
        // Remove from current position
        lru_list.erase(it->second.lru_iter);
        // Move to front (MRU position)
        lru_list.push_front(addr);
        // Update iterator
        it->second.lru_iter = lru_list.begin();
    }
}

void
VictimCache::allocate(Addr addr, const DataBlock &data)
{
    // If entry already exists, just update it and move to MRU
    auto it = entries.find(addr);
    if (it != entries.end()) {
        it->second.data = data;
        updateLRU(addr);
        //warn("[VictimCache] Updated existing entry %#x (moved to MRU)\n", addr);
        return;
    }
    
    // If full, evict LRU entry
    if (entries.size() >= (size_t)m_size) {
        // LRU is at back of list
        Addr lru_addr = lru_list.back();
        lru_list.pop_back();
        entries.erase(lru_addr);
        //warn("[VictimCache] Evicted LRU entry %#x to make room for %#x\n", 
        //     lru_addr, addr);
    }
    
    // Add new entry at front (MRU position)
    lru_list.push_front(addr);
    VCEntry new_entry;
    new_entry.data = data;
    new_entry.lru_iter = lru_list.begin();
    entries[addr] = new_entry;
    
    //warn("[VictimCache] Allocated %#x, total entries: %d/%d\n", 
    //     addr, entries.size(), m_size);
}

bool
VictimCache::isTagPresent(Addr addr) const
{
    //warn("[VictimCache] TagChecked %#x\n", addr);
    return entries.find(addr) != entries.end();
}

void
VictimCache::deallocate(Addr addr)
{
    auto it = entries.find(addr);
    if (it != entries.end()) {
        // Remove from LRU list
        lru_list.erase(it->second.lru_iter);
        // Remove from entries
        entries.erase(it);
        //warn("[VictimCache] Deallocated %#x\n", addr);
    }
}

DataBlock
VictimCache::getData(Addr addr)
{
    auto it = entries.find(addr);
    if (it == entries.end()) {
        //warn("[VictimCache] getData miss for %#x\n", addr);
        return DataBlock();
    }
    
    // Update LRU on access
    updateLRU(addr);
    //warn("[VictimCache] getData hit for %#x (moved to MRU)\n", addr);
    
    return it->second.data;
}

} // namespace ruby
} // namespace gem5
