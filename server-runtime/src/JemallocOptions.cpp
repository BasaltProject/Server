// Few arenas and a quick purge keep the resident size near glibc's while generation stops contending on the heap.
extern "C" const char* malloc_conf;
const char* malloc_conf = "background_thread:true,narenas:4,dirty_decay_ms:1000,muzzy_decay_ms:0,"
                          "thp:never,metadata_thp:disabled,tcache_max:1024";
