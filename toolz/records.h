#pragma once
#include "travel.h"
#include <array>
#include <cstring>
namespace toolz {
using Homes=std::array<Point,3>;
inline uint32_t crc(const uint8_t* b,size_t n){
    uint32_t v=~0u;
    while(n--){
        v^=*b++;
        for(int i=0;i<8;i++)v=(v>>1)^((0u-(v&1u))&0xedb88320u);
    }
    return ~v;
}
template<class T> T get(const uint8_t* p){
    T v;std::memcpy(&v,p,sizeof v);return v;
}
// A2 LND5 field snapshots. Only take placed doors, never the wallet or a handle.
inline unsigned doors(const uint8_t* p,size_t bytes,Homes& result){
    if(bytes<143||bytes>12288||std::memcmp(p,"LND5\2",5)||
       crc(p,bytes-4)!=get<uint32_t>(p+bytes-4))return 0;
    Homes parsed{};
    size_t i=13;
    for(Point& home:parsed){
        if(i+42>bytes-4||p[i]>2||p[i+41]>64)return 0;
        if(p[i]){
            home={float(get<double>(p+i+1)),float(get<double>(p+i+9)),float(get<double>(p+i+17))};
            if(!valid(home))return 0;
        }
        int items=p[i+41];i+=42;
        for(int k=0;k<items;k++){
            if(i+18>bytes-4||p[i+17]>1)return 0;
            i+=18+12*p[i+17];
        }
    }
    unsigned seq=get<uint32_t>(p+5);
    if(i!=bytes-4||!seq)return 0;
    result=parsed;return seq;
}
struct Favorites {
    uint32_t magic=0x315a544c;
    Point points[8]{};
    uint32_t checksum=0;
    uint32_t hash()const{return crc(reinterpret_cast<const uint8_t*>(points),sizeof points);}
    bool ok()const{return magic==0x315a544c&&checksum==hash();}
};
static_assert(sizeof(Favorites)==104);
}
