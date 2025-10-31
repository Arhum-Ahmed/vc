from m5.params import *
from m5.SimObject import SimObject

class VictimCache(SimObject):
    type = 'VictimCache'
    cxx_header = "mem/ruby/structures/VictimCache.hh"
    cxx_class = 'gem5::ruby::VictimCache'
    size = Param.Int(4, "Number of victim cache entries")
