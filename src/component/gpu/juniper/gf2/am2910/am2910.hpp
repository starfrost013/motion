/* 
    m  o  t  i  o  n
    The SGI Emulator

    Copyright (c)2026 starfrost

    am2910.hpp: The AMD Am2910 Microcode Sequencer
    This one controls the AM2903...To perform actions

    AM2903 is control side
    
     
    Source: https://www.datasheets360.com/pdf/-6069213202016663880
*/

#pragma once
#include <component/component.hpp>
#include <component/gpu/juniper/gf2/am2903/am2903.hpp>
#include <component/gpu/juniper/gf2/gf2_ucode.hpp>

namespace Motion
{
    #define AM2910_STACK_SIZE           5
    #define AM2910_LOG_PREFIX           "GF2 FBC Microinstruction Sequencer (AMD Am2910)"

    #define AM2910_CONDITION_IFTRUE     0x00
    #define AM2910_CONDITION_IFNEG      0x01
    #define AM2910_CONDITION_IFOVF      0x02
    #define AM2910_CONDITION_IFNZ       0x03
    #define AM2910_CONDITION_IFZ        0x04
    #define AM2910_CONDITION_IFNNEG     0x05
    #define AM2910_CONDITION_IFNFLAG    0x06
    #define AM2910_CONDITION_IFFALSE    0x07

    extern Cvar* ucode_debug;

    class AM2910
    {
    public: 
        AM2910(AM2903* new2903, GF2Ucode* ucode)
        {
            if (!new2903)
                Logger::Log(AM2910_LOG_PREFIX, "AM2910::AM2910(): Am2903 IS NULL!", LogChannels::FatalError);

            the2903 = new2903;
            this->ucode = ucode;
        }

        void Start(uint16_t pcCtr, uint16_t words[]);
        void Tick();

        uint16_t StackPush();
        void StackPop();

        /// @brief Basically goes HEY 2903, EXECUTE THIS MICROCODE NOW!
        /// @param nextUcode the microcode instruction to execute
        void YellAt2903(uint16_t nextUcode);

        void Perform2903Op();

    private: 
        bool stackFull;

        // WARNING: YOU MUST AND WITH 0xFFF! BITS 15-12 DO NOT EXIST! IF YOU SEE VALUE OF >=0X1000, IT'S INVALID!

        GF2Ucode* ucode; 
        
        // LIFO 
        uint16_t pcCtr;                         // on zero, execute NEXT instruction
        uint16_t pcReg;        
        uint16_t stack[AM2910_STACK_SIZE];
        uint8_t stackPtr; 
        uint16_t d;                             // Direct input

        AM2903* the2903;                        // used to contrl us. this code sucks but it's r&d
        bool running = false; 

        std::vector<uint64_t> fbcDebugSetup;

    }; 
};