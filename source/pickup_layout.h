#pragma once
#include "encounters.h"

typedef struct {
    uint16_t index,axis;
    uint32_t bits;
} PickupCoordinate;
typedef struct {
    unsigned offset;
    uint16_t original,keep,changes;
    const PickupCoordinate *positions;
} PickupLayout;

// Version 7 has a 20-byte header and 23-byte records. The console lists
// keep the same order, names, types and flags. Only trailing studs may go.
static inline bool apply_pickups(const PickupLayout *p,unsigned char *data,unsigned bytes) {
    if (!p || !data || p->offset<4 || p->offset>bytes || p->keep>p->original ||
        (p->changes && !p->positions)) return false;
    unsigned before=20+23*p->original,after=20+23*p->keep;
    unsigned char *section=data+p->offset;
    if (before>bytes-p->offset || pack_word(section-4)!=before ||
        pack_word(section)!=7 || pack_word(section+4)!=p->original) return false;
    for (unsigned i=p->keep;i<p->original;i++) {
        unsigned type=section[20+i*23+20];
        if (type!='s' && type!='g' && type!='b') return false;
    }
    for (unsigned i=0;i<p->changes;i++)
        if (p->positions[i].index>=p->keep || p->positions[i].axis>2) return false;
    for (unsigned i=0;i<p->changes;i++) {
        PickupCoordinate c=p->positions[i];
        memcpy(section+20+23*c.index+8+4*c.axis,&c.bits,4);
    }
    uint32_t count=p->keep;
    memcpy(section-4,&after,4);
    memcpy(section+4,&count,4);
    memmove(section+after,section+before,bytes-p->offset-before);
    return true;
}

// Coordinate bits use the Xbox 360 layout. PS3 omits five trailing
// New Town records but agrees on the positions of all shared pickups.
static const PickupCoordinate new_town_coordinates[]={
    {188,0,0xc09d4257u}, {188,2,0xc05abb25u}, {190,0,0xc0a4ce38u}, {190,2,0xc07139e1u},
    {191,0,0xc0afd430u}, {191,2,0xc080931bu}, {193,0,0xc0cce3c1u}, {193,2,0xc086b157u},
    {194,0,0xc0da2062u}, {194,2,0xc083973du}, {195,0,0xc0a0b94au}, {195,2,0xc02fb76cu},
    {197,0,0xc0f5ee59u}, {197,2,0xc0613975u}, {198,0,0xc0ff704cu}, {198,2,0xc05b15e9u},
    {199,0,0xc1055654u}, {199,2,0xc05983e7u}, {201,0,0xc111570eu}, {201,2,0xc06d52b7u},
    {203,0,0xc114476bu}, {203,2,0xc093db58u}, {204,0,0xc1123e9du}, {204,1,0xbd235c08u},
    {204,2,0xc0a02940u}, {205,0,0xc10e3eb4u}, {205,2,0xc0a8bb6bu}, {206,0,0xc1017e59u},
    {206,2,0xc0b7b5abu}, {208,0,0xc0e99954u}, {208,2,0xc0c00b56u}, {210,0,0xc0d405a4u},
    {210,2,0xc0cd3784u}, {211,0,0xc0cf15deu}, {211,2,0xc0d7a580u}, {212,0,0xc0c6e7d4u},
    {212,2,0xc0e35295u}, {213,0,0xc0bbdb77u}, {213,2,0xc0eb65d2u}, {214,0,0xc0afbcafu},
    {214,2,0xc0ee44b6u}, {215,0,0xc0a23372u}, {215,2,0xc0eacc1bu}, {216,0,0xc09543aeu},
    {216,2,0xc0e4b998u}, {217,0,0xc08a625du}, {217,2,0xc0db6fccu}, {218,0,0xc083a398u},
    {218,2,0xc0ce3a2cu}, {219,0,0xc081ad89u}, {219,2,0xc0c18318u}, {220,0,0xc086a080u},
    {220,2,0xc0b6f754u}, {221,0,0xc092dfaau}, {221,2,0xc0af9474u}, {222,0,0xc0a2208au},
    {222,2,0xc0ae2222u}, {223,0,0xc09c9435u}, {223,2,0xc042e9a5u}, {224,0,0xc108b00au},
    {224,2,0xc0b0ea8fu}, {225,0,0xc0e3398du}, {225,2,0xc07ac761u}, {227,0,0xc0fcbd6fu},
    {227,2,0xc08845b4u}, {228,0,0xc1009e96u}, {228,2,0xc0979b0du}, {229,0,0xc10eb9b0u},
    {229,2,0xc0859fefu},
};
static const PickupCoordinate kashyyyk_d_coordinates[]={
    {67,1,0x40d4a564u},
};
static const PickupCoordinate temple_c_coordinates[]={
    {337,1,0x40a32194u},
};
static const PickupCoordinate deathstarrescue_b_coordinates[]={
    {166,1,0x40113528u}, {176,1,0x3fa7b3cfu},
};
