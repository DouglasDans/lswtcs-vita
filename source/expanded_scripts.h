#pragma once
#include <stdatomic.h>
#include "encounters.h"
#include "story_scripts.h"
#include "hub_population.h"

// Larger scripts are borrowed by NuMemFileOpen. Keep one immutable result
// per scene instead of changing pack offsets or allocating on each load.
static inline bool expand_into(char *out, unsigned capacity, const char *in, unsigned n,
                               const ScriptEdit *edits, unsigned count) {
    unsigned cursor=0, used=0;
    for (unsigned i=0; i<count; ++i) {
        ScriptEdit e=edits[i];
        if (e.at<cursor || e.at>n || e.remove>n-e.at || !e.insert) return false;
        unsigned copy=e.at-cursor;
        size_t add=strlen(e.insert);
        if (copy>capacity-used || add>capacity-used-copy) return false;
        memcpy(out+used,in+cursor,copy);
        used+=copy;
        memcpy(out+used,e.insert,add);
        used+=add;
        cursor=e.at+e.remove;
    }
    if (n-cursor!=capacity-used) return false;
    memcpy(out+used,in+cursor,n-cursor);
    return true;
}

static inline StoryData expanded_script(const char *data, unsigned n) {
    if (n==13894) return hub_population(data,n);
    static char hangar[2736], rider[1550];
    static atomic_uint status[2];
    const unsigned index=n==994;
    if (!data || (n!=2222 && !index) ||
        script_signature(data,n)!=(index ? 0x5e3b160au : 0x915431a9u)) return (StoryData){0};
    char *out=index?rider:hangar;
    unsigned length=index?sizeof rider:sizeof hangar;
    unsigned state=0;
    if (atomic_compare_exchange_strong(&status[index],&state,1)) {
        bool ok=false;
        if (!index) {
            // Dooku B. Reuse the local spawn instruction five times, one
            // enemy at a time, interleaved with the console's facing delay.
            char one[114];
            memcpy(one,data+1646,113);
            one[29]='1';
            one[113]=0;
            const char delay[]="\t\tFacePlayer \"0.5\"\r\n";
            ScriptEdit steps[10];
            for (unsigned i=0;i<9;++i)
                steps[i]=(ScriptEdit){1646,i==8?113:0,i%2?delay:one};
            steps[9]=(ScriptEdit){2017,18,""};
            ok=expand_into(out,length,data,n,steps,10);
        } else {
            // Both WALKER locators exist in the three Kashyyyk B graphs.
            static const char patrol[] =
        "state ChooseWalkLocator\r\n"
        "{\r\n"
        "Conditions\r\n"
        "{\r\n"
        "if CurrentLocatorIs \"walker2\" == 1 goto SetWalkLocator\r\n"
        "if PreviousResult == 0 goto SetWalkLocator2\r\n"
        "}\r\n"
        "Actions\r\n"
        "{\r\n"
        "GoToLocator \"walker\"\r\n"
        "}\r\n"
        "}\r\n"
        "state SetWalkLocator\r\n"
        "{\r\n"
        "Conditions\r\n"
        "{\r\n"
        "}\r\n"
        "Actions\r\n"
        "{\r\n"
        "SetLocator \"name=walker\"\r\n"
        "SetState \"Walk\"\r\n"
        "}\r\n"
        "}\r\n"
        "state SetWalkLocator2\r\n"
        "{\r\n"
        "Conditions\r\n"
        "{\r\n"
        "}\r\n"
        "Actions\r\n"
        "{\r\n"
        "SetLocator \"name=walker2\"\r\n"
        "SetState \"Walk\"\r\n"
        "}\r\n"
        "}\r\n"
        "state Walk\r\n"
        "{\r\n"
        "Conditions\r\n"
        "{\r\n"
        "if GotOpponent == 1 goto Attack\r\n"
        "}\r\n"
        "Actions\r\n"
        "{\r\n"
        "GoToLocator \"walker\" \"1\"\r\n"
        "SetState \"ChooseWalkLocator\"\r\n"
        "}\r\n"
        "}\r\n";
            static const ScriptEdit steps[]={
                {57,5,"ATST"}, {354,5,"ATST"}, {420,7,"utOfATST"},
                {499,0,"\t\tSetState \"Walk\"\r\n"}, {522,7,"utOfATST"}, {603,0,patrol}
            };
            ok=expand_into(out,length,data,n,steps,sizeof steps/sizeof steps[0]);
        }
        if (ok && script_signature(out,length)==(index?0xd5852c62u:0xd35b8a48u)) state=2;
        else state=3;
        atomic_store(&status[index],state);
    }
    return state==2 ? (StoryData){out,length} : (StoryData){0};
}

// The restored Palace manifest is identical to the stock manifest. Only
// suppress the extra processor when the embedded Level1 trigger is present.
// AIScriptLoadAllPakFile asks for the manifest immediately before opening it.
static inline bool palace_hint_present(const unsigned char *pack,unsigned id,
                                       const char *item,unsigned bytes) {
    return pack && item && id==6 && bytes==41 && pack_word(pack+8)==20273 &&
           pack_word(pack+4)==7 && item==(const char *)pack+3363 &&
           pack_word(pack+24+4*28+4)==2498 && pack_word(pack+24+4*28+8)==322 &&
           script_signature((const char *)pack+2498,322)==0x418f9ffdu;
}
