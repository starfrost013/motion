/* 
    m  o  t  i  o  n
    The SGI Emulator

    Copyright (c)2026-2027 starfrost

    6502.hpp : a 6502 emulator. used to validate coherent. only instruction level. kind of crap
*/

#include <Motion.hpp>
#include "component/component.hpp"

namespace Motion
{
    #define CPU6502_ADDRESS_SPACE_SIZE          0xFFFF
    #define LOG_PREFIX_6502                     "Motion6502"

    enum class Operation
    {
        ADC,                                        // add
        AND,                                        // and
        ASL,                                        // bitshift arithmetic
        BCC, BCS, BEQ,                              // branch on carry / zero
        BIT,                                        // bit test 
        BMI, BNE, BPL,                              // branch on plus
        BRK,                                        // break
        BVC, BVS,                                   // branch on overflow
        CLC, CLD, CLI, CLV,                         // clear
        CMP, CPX, CPY,                              // compare
        DEC, DEX, DEY,                              // decrement
        EOR,                                        // XOR
        INC, INX, INY,                              // Increment
        JMP, JSR,                                   // Jump
        LDA, LDX, LDY,                              // Load
        LSR,                                        // Bitshift Logical
        NOP,                                        // nothing
        ORA,                                        // logical OR 
        PHA, PHP,                                   // Push
        PLA, PLP,                                   // Pop
        ROL, ROR,                                   // Bitshift
        RTI, RTS,                                   // Return
        SBC, SEC, SED, SEI, STA, STX, STY,          // Set
        TAX, TAY, TSX, TXA, TXS, TYA,               // Transfer
        ALR, ANC, ANC2, ANE, ARR, DCP, ISC, LAS,    // Invalid shit 1
        LXA, RLA, RRA, SAX, SBX, SHX, SHY, SLO,     // Invalid shit 2
        SRE, TAS, USBC,                             // Invalid shit 3
        CRASH,                                      // Crash CPU [Invalid Operation]
    };

    enum class AddressMode
    {
        Absolute,                                   // absolute 16
        AbsoluteX,                                  // x-indexed absolute
        AbsoluteY,                                  // y-indexed absolute
        Immediate,                                  // immediate byte      
        Implied,                                    // ignore, implied by instruction
        Indirect,                                   // indirect
        IndirectX,                                  // x-indexed indirect
        IndirectY,                                  // y-indexed indirect
        Relative,                                   // signed byte
        Zeropage,                                   // ZP 
        ZeropageX,                                  // x-indexed ZP
        ZeropageY,                                  // y-indexed ZP
    };

    /// @brief 6502 configuration flags for various
    enum class CPU6502Type
    {
        NMOS,                                       // NMOS including illegal opcodes
        CMOS,                                       // 65c02
        CMOS_65C12,                                 // 65c12 (BBC Master)
    }; 

    class CPU6502 : public Component
    {

    public: 
        void Start() override;
        void Tick() override;

    private: 

        // the KIL/JAM instruction was run.
        // The CPU wasn't indicated to do anything in any of its T-states.
        // Therefore, operation of the CPU has become literally impossible until RESET.
        bool killed = false;
        
        struct CPU6502Instruction;
       
        using CPU6502InstructionMethodPtr = void (CPU6502::*)(CPU6502Instruction);

        struct CPU6502Instruction
        {
            Operation operation; // used by the disassembler
            // timing is best modelled as on the address mode, implemented in tick 
            AddressMode addrMode;
            CPU6502InstructionMethodPtr ptr;    
        };

        uint8_t x;
        uint8_t y;
        uint8_t a;

        uint16_t pc; 
        
        uint16_t sp;                                // ff00-ffff, treated as a 16 bit value because it is a bit easier to deal with e.g. ram[sp] type acccess
        
        /// @brief get an 8-bit sp
        /// @return the sp (top 8 bits masked - ff00..ffff)
        uint8_t GetSP() { return sp & 0xFF; };

        void SetSP(uint8_t sp)
        {
            if (sp > 0xFF)
                Logger::Log(LOG_PREFIX_6502, "Motion6502 Internal Error: tried to set SP to above 0xFF?!", LogChannels::Error);

            sp = 0xFF00 | sp;
        }

        // Valid Opcodes
        void Op_ADC(CPU6502Instruction opcode);
        void Op_AND(CPU6502Instruction opcode);
        void Op_ASL(CPU6502Instruction opcode);
        void Op_BCC(CPU6502Instruction opcode);
        void Op_BCS(CPU6502Instruction opcode);
        void Op_BEQ(CPU6502Instruction opcode);
        void Op_BIT(CPU6502Instruction opcode);
        void Op_BMI(CPU6502Instruction opcode);
        void Op_BNE(CPU6502Instruction opcode);
        void Op_BPL(CPU6502Instruction opcode);
        void Op_BRK(CPU6502Instruction opcode);
        void Op_BVC(CPU6502Instruction opcode);
        void Op_BVS(CPU6502Instruction opcode);
        void Op_CLC(CPU6502Instruction opcode);
        void Op_CLD(CPU6502Instruction opcode);
        void Op_CLI(CPU6502Instruction opcode);
        void Op_CLV(CPU6502Instruction opcode);
        void Op_CMP(CPU6502Instruction opcode);
        void Op_CPX(CPU6502Instruction opcode);
        void Op_CPY(CPU6502Instruction opcode);
        void Op_DEC(CPU6502Instruction opcode);
        void Op_DEX(CPU6502Instruction opcode);
        void Op_DEY(CPU6502Instruction opcode);
        void Op_EOR(CPU6502Instruction opcode);
        void Op_INC(CPU6502Instruction opcode);
        void Op_INX(CPU6502Instruction opcode);
        void Op_INY(CPU6502Instruction opcode);
        void Op_JMP(CPU6502Instruction opcode);
        void Op_JSR(CPU6502Instruction opcode);
        void Op_LDA(CPU6502Instruction opcode);
        void Op_LDX(CPU6502Instruction opcode);
        void Op_LDY(CPU6502Instruction opcode);
        void Op_LSR(CPU6502Instruction opcode);
        void Op_NOP(CPU6502Instruction opcode);
        void Op_ORA(CPU6502Instruction opcode);
        void Op_PHA(CPU6502Instruction opcode);
        void Op_PHP(CPU6502Instruction opcode);
        void Op_PLA(CPU6502Instruction opcode);
        void Op_PLP(CPU6502Instruction opcode);
        void Op_ROL(CPU6502Instruction opcode);
        void Op_ROR(CPU6502Instruction opcode);
        void Op_RTI(CPU6502Instruction opcode);
        void Op_RTS(CPU6502Instruction opcode);
        void Op_SBC(CPU6502Instruction opcode);
        void Op_SEC(CPU6502Instruction opcode);
        void Op_SED(CPU6502Instruction opcode);
        void Op_SEI(CPU6502Instruction opcode);
        void Op_STA(CPU6502Instruction opcode);
        void Op_STX(CPU6502Instruction opcode);
        void Op_STY(CPU6502Instruction opcode);
        void Op_TAX(CPU6502Instruction opcode);
        void Op_TAY(CPU6502Instruction opcode);
        void Op_TSX(CPU6502Instruction opcode);
        void Op_TXA(CPU6502Instruction opcode);
        void Op_TXS(CPU6502Instruction opcode);
        void Op_TYA(CPU6502Instruction opcode);

        // Invalid Opcodes
        void Op_ALR(CPU6502Instruction opcode);
        void Op_ANC(CPU6502Instruction opcode);
        void Op_ANC2(CPU6502Instruction opcode);
        void Op_ANE(CPU6502Instruction opcode);
        void Op_ARR(CPU6502Instruction opcode);
        void Op_DCP(CPU6502Instruction opcode);
        void Op_ISC(CPU6502Instruction opcode);
        void Op_LAS(CPU6502Instruction opcode);
        void Op_LAX(CPU6502Instruction opcode);
        void Op_LXA(CPU6502Instruction opcode);
        void Op_RLA(CPU6502Instruction opcode);
        void Op_RRA(CPU6502Instruction opcode);
        void Op_SAX(CPU6502Instruction opcode);
        void Op_SBX(CPU6502Instruction opcode);
        void Op_SHA(CPU6502Instruction opcode);
        void Op_SHX(CPU6502Instruction opcode);
        void Op_SHY(CPU6502Instruction opcode);
        void Op_SLO(CPU6502Instruction opcode);
        void Op_SRE(CPU6502Instruction opcode);
        void Op_TAS(CPU6502Instruction opcode);
        void Op_USBC(CPU6502Instruction opcode);
        void Op_NOPIllegal(CPU6502Instruction opcode);
        void Op_CRASH(CPU6502Instruction opcode);

        static constexpr CPU6502Instruction instructions[] = 
        {
            // INDEX IS OPCODE!
            { Operation::BRK, AddressMode::Implied, &CPU6502::Op_BRK },
            { Operation::ORA, AddressMode::IndirectX, &CPU6502::Op_ORA },
            { Operation::CRASH, AddressMode::Implied, &CPU6502::Op_CRASH },
        };
    };
}