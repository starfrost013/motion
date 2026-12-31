/* 
    m  o  t  i  o  n
    The SGI Emulator

    Copyright (c)2026-2027 starfrost

    6502.hpp : a 6502 emulator. used to validate coherent. only instruction level. kind of crap
*/

#include <Motion.hpp>
#include <component/addrspace.hpp>
#include "component/component.hpp"

namespace Motion
{
    #define CPU6502_INITIAL_RESET_VECTOR            0xFFFC              // read from here to start
    #define CPU6502_ADDRESS_SPACE_SIZE              0xFFFF
    #define LOG_PREFIX_6502                         "Motion6502"

    #define CPU6502_MASK_FLAG_CARRY                 (1 << 0)
    #define CPU6502_MASK_FLAG_ZERO                  (1 << 1)
    #define CPU6502_MASK_FLAG_INTERRUPT             (1 << 2)
    #define CPU6502_MASK_FLAG_DECIMAL               (1 << 3)
    #define CPU6502_MASK_FLAG_BREAK                 (1 << 4)
    #define CPU6502_MASK_FLAG_OVERFLOW              (1 << 6)
    #define CPU6502_MASK_FLAG_NEGATIVE              (1 << 7)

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
        LAX, SHA, SRE, TAS, USBC,                   // Invalid shit 3
        KIL,                                        // Crash CPU [Invalid Operation]
    };

    enum class AddressMode
    {
        Accumulator,                                // accumlator a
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
        NMOS_2A03,                                  // NMOS - No Decimal (NES)
        CMOS,                                       // 65c02
        CMOS_65C12,                                 // 65c12 (BBC Master)
    }; 

    class CPU6502 : public Component
    {

    public: 
        void Start() override;
        void Reset() override;
        void Tick() override;

        CPU6502Type type = CPU6502Type::NMOS; 
    private: 

        //
        // STRUCTS
        //

        struct CPU6502Instruction;
       
        using CPU6502InstructionMethodPtr = void (CPU6502::*)(CPU6502Instruction);

        struct CPU6502Instruction
        {
            Operation operation;                // used by the disassembler
                                                // timing is best modelled as on the address mode, implemented in tick 
            AddressMode addrMode;
            int32_t sizeBytes;                  // easy to put here
            CPU6502InstructionMethodPtr ptr;    
        };

        //
        // FIELDS
        //

        // the KIL/JAM instruction was run.
        // The CPU wasn't indicated to do anything in any of its T-states.
        // Therefore, operation of the CPU has become literally impossible until RESET.
        bool killed = false;

        //
        // REGISTERS
        //

        uint8_t x;
        uint8_t y;
        uint8_t a;
        uint8_t status;                             // flags

        uint16_t pc; 
        
        uint16_t sp;                                // ff00-ffff, treated as a 16 bit value because it is a bit easier to deal with e.g. ram[sp] type acccess
        
        /// @brief get an 8-bit sp
        /// @return the sp (top 8 bits masked - ff00..ffff)
        uint8_t GetSP() { return sp & 0xFF; };

        void SetSP(uint8_t sp)
        {
            if (sp > 0xFF)
                Logger::Log(LOG_PREFIX_6502, "Motion6502 Internal Error: tried to set SP to above 0x(FF)FF?!", LogChannels::Error);

            sp = 0xFF00 | sp;
        }

        //
        // METHODS (NON-OPCODE)
        //

        // why would we even need read32
        // put ti in anyway

        uint8_t Read8(size_t addr) override { return AddrSpace::ReadU8(addr); }; 
        uint16_t Read16(size_t addr) override { return AddrSpace::ReadU16(addr); };  
        uint32_t Read32(size_t addr) override { return AddrSpace::ReadU32(addr); }; 

        void Write8(size_t addr, uint8_t value) override { AddrSpace::WriteU8(addr, value); }; 
        void Write16(size_t addr, uint16_t value) override { AddrSpace::WriteU16(addr, value); }; 
        void Write32(size_t addr, uint32_t value) override { AddrSpace::WriteU32(addr, value); }; 

        //
        // Flag stuff
        // 

        bool GetFlagC() { return (status & CPU6502_MASK_FLAG_CARRY); };
        bool GetFlagZ() { return (status & CPU6502_MASK_FLAG_ZERO); };
        bool GetFlagI() { return (status & CPU6502_MASK_FLAG_INTERRUPT); };
        bool GetFlagD() { return (status & CPU6502_MASK_FLAG_DECIMAL); };
        bool GetFlagB() { return (status & CPU6502_MASK_FLAG_BREAK); };
        bool GetFlagO() { return (status & CPU6502_MASK_FLAG_OVERFLOW); };
        bool GetFlagN() { return (status & CPU6502_MASK_FLAG_NEGATIVE); };

        void SetFlagN(uint8_t result) { (result & 0x80) ? status |= CPU6502_MASK_FLAG_NEGATIVE : status &= ~CPU6502_MASK_FLAG_NEGATIVE; };
        void SetFlagZ(uint8_t result) { (result == 0x00) ? status |= CPU6502_MASK_FLAG_ZERO : status &= ~CPU6502_MASK_FLAG_ZERO; };
        
        // should these be in cpu ? or in each opcode?
        void SetFlagB(bool result) { (result) ? status |= CPU6502_MASK_FLAG_BREAK : status &= ~CPU6502_MASK_FLAG_BREAK; }
        void SetFlagO(bool result) { (result) ? status |= CPU6502_MASK_FLAG_OVERFLOW : status &= ~CPU6502_MASK_FLAG_OVERFLOW; }
        void SetFlagC(bool result) { (result) ? status |= CPU6502_MASK_FLAG_CARRY : status &= ~CPU6502_MASK_FLAG_CARRY; }
        void SetFlagI(bool result) { (result) ? status |= CPU6502_MASK_FLAG_INTERRUPT : status &= ~CPU6502_MASK_FLAG_INTERRUPT; }
        void SetFlagD(bool result) { (result) ? status |= CPU6502_MASK_FLAG_DECIMAL : status &= ~CPU6502_MASK_FLAG_DECIMAL; }


        //
        // OPCODES
        //
        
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
        void Op_KIL(CPU6502Instruction opcode);

        static constexpr CPU6502Instruction instructions[] = 
        {
            // INDEX IS OPCODE! 00...0f
            { Operation::BRK, AddressMode::Implied, 1, &CPU6502::Op_BRK },
            { Operation::ORA, AddressMode::IndirectX, 2, &CPU6502::Op_ORA },
            { Operation::KIL, AddressMode::Implied, 1, &CPU6502::Op_KIL },
            { Operation::SLO, AddressMode::IndirectX, 2, &CPU6502::Op_SLO }, 
            { Operation::NOP, AddressMode::Zeropage, 2, &CPU6502::Op_NOPIllegal }, 
            { Operation::ORA, AddressMode::Zeropage, 2, &CPU6502::Op_ORA }, 
            { Operation::ASL, AddressMode::Zeropage, 2, &CPU6502::Op_ASL }, 
            { Operation::SLO, AddressMode::Zeropage, 2, &CPU6502::Op_SLO }, 
            { Operation::PHP, AddressMode::Implied, 1, &CPU6502::Op_PHP }, 
            { Operation::ORA, AddressMode::Immediate, 2, &CPU6502::Op_ORA }, 
            { Operation::ASL, AddressMode::Accumulator, 1, &CPU6502::Op_ASL }, 
            { Operation::ANC, AddressMode::Immediate, 2, &CPU6502::Op_ANC },
            { Operation::NOP, AddressMode::Absolute, 3, &CPU6502::Op_NOPIllegal },
            { Operation::ORA, AddressMode::Absolute, 3, &CPU6502::Op_ORA }, 
            { Operation::ASL, AddressMode::Absolute, 3, &CPU6502::Op_ASL },         
            { Operation::SLO, AddressMode::Absolute, 3, &CPU6502::Op_SLO }, 
            // 10...1f
            { Operation::BPL, AddressMode::Relative, 2, &CPU6502::Op_BPL },
            { Operation::ORA, AddressMode::IndirectY, 2, &CPU6502::Op_ORA },
            { Operation::KIL, AddressMode::Implied, 1, &CPU6502::Op_KIL },
            { Operation::SLO, AddressMode::IndirectY, 2, &CPU6502::Op_SLO }, 
            { Operation::NOP, AddressMode::ZeropageX, 2, &CPU6502::Op_NOPIllegal }, 
            { Operation::ORA, AddressMode::ZeropageX, 2, &CPU6502::Op_ORA }, 
            { Operation::ASL, AddressMode::ZeropageX, 2, &CPU6502::Op_ASL }, 
            { Operation::SLO, AddressMode::ZeropageX, 2, &CPU6502::Op_SLO }, 
            { Operation::CLC, AddressMode::Implied, 1, &CPU6502::Op_CLC },
            { Operation::ORA, AddressMode::AbsoluteY, 3, &CPU6502::Op_ORA }, 
            { Operation::NOP, AddressMode::Implied, 1, &CPU6502::Op_NOPIllegal }, 
            { Operation::SLO, AddressMode::AbsoluteY, 3, &CPU6502::Op_SLO }, 
            { Operation::NOP, AddressMode::AbsoluteX, 3, &CPU6502::Op_NOPIllegal }, 
            { Operation::ORA, AddressMode::AbsoluteX, 3, &CPU6502::Op_ORA }, 
            { Operation::ASL, AddressMode::AbsoluteX, 3, &CPU6502::Op_ASL }, 
            { Operation::SLO, AddressMode::AbsoluteX, 3, &CPU6502::Op_SLO }, 
            // 20...2f
            { Operation::JSR, AddressMode::Absolute, 3, &CPU6502::Op_JSR },
            { Operation::AND, AddressMode::IndirectX, 2, &CPU6502::Op_AND }, 
            { Operation::KIL, AddressMode::Implied, 1, &CPU6502::Op_KIL },
            { Operation::RLA, AddressMode::IndirectX, 2, &CPU6502::Op_RLA },
            { Operation::BIT, AddressMode::Zeropage, 2, &CPU6502::Op_BIT },
            { Operation::AND, AddressMode::Zeropage, 2, &CPU6502::Op_AND },
            { Operation::ROL, AddressMode::Zeropage, 2, &CPU6502::Op_ROL },
            { Operation::RLA, AddressMode::Zeropage, 2, &CPU6502::Op_RLA },
            { Operation::PLP, AddressMode::Implied, 1, &CPU6502::Op_PLP },
            { Operation::AND, AddressMode::Immediate, 2, &CPU6502::Op_AND },
            { Operation::ROL, AddressMode::Accumulator, 1, &CPU6502::Op_ROL },
            { Operation::ANC, AddressMode::Immediate, 2, &CPU6502::Op_ANC },
            { Operation::BIT, AddressMode::Absolute, 3, &CPU6502::Op_BIT },
            { Operation::AND, AddressMode::Absolute, 3, &CPU6502::Op_AND },
            { Operation::ROL, AddressMode::Absolute, 3, &CPU6502::Op_ROL },
            { Operation::RLA, AddressMode::Absolute, 3, &CPU6502::Op_RLA },
            // 30...3f
            { Operation::BMI, AddressMode::Relative, 2, &CPU6502::Op_BMI },
            { Operation::AND, AddressMode::IndirectY, 2, &CPU6502::Op_AND },
            { Operation::KIL, AddressMode::Implied, 1, &CPU6502::Op_KIL },
            { Operation::RLA, AddressMode::IndirectY, 2, &CPU6502::Op_RLA },
            { Operation::NOP, AddressMode::ZeropageX, 2, &CPU6502::Op_NOPIllegal }, 
            { Operation::AND, AddressMode::ZeropageX, 2, &CPU6502::Op_AND },
            { Operation::ROL, AddressMode::ZeropageX, 2, &CPU6502::Op_ROL },
            { Operation::RLA, AddressMode::ZeropageX, 2, &CPU6502::Op_RLA },
            { Operation::SEC, AddressMode::Implied, 1, &CPU6502::Op_SEC },
            { Operation::AND, AddressMode::AbsoluteY, 3, &CPU6502::Op_AND },
            { Operation::NOP, AddressMode::Implied, 1, &CPU6502::Op_NOPIllegal },
            { Operation::RLA, AddressMode::AbsoluteY, 3, &CPU6502::Op_RLA },
            { Operation::NOP, AddressMode::AbsoluteX, 3, &CPU6502::Op_NOPIllegal },
            { Operation::AND, AddressMode::AbsoluteX, 3, &CPU6502::Op_AND },
            { Operation::ROL, AddressMode::AbsoluteX, 3, &CPU6502::Op_ROL },
            { Operation::RLA, AddressMode::AbsoluteX, 3, &CPU6502::Op_RLA },
            // 40...4f
            { Operation::RTI, AddressMode::Implied, 1, &CPU6502::Op_RTI },
            { Operation::EOR, AddressMode::IndirectX, 2, &CPU6502::Op_EOR },
            { Operation::KIL, AddressMode::Implied, 1, &CPU6502::Op_KIL },
            { Operation::SRE, AddressMode::IndirectX, 2, &CPU6502::Op_SRE },
            { Operation::NOP, AddressMode::Zeropage, 2, &CPU6502::Op_NOPIllegal },
            { Operation::EOR, AddressMode::Zeropage, 2, &CPU6502::Op_EOR },
            { Operation::LSR, AddressMode::Zeropage, 2, &CPU6502::Op_LSR },
            { Operation::SRE, AddressMode::Zeropage, 2, &CPU6502::Op_SRE },
            { Operation::PHA, AddressMode::Implied, 1, &CPU6502::Op_PHA },
            { Operation::EOR, AddressMode::Immediate, 2, &CPU6502::Op_EOR },
            { Operation::LSR, AddressMode::Accumulator, 1, &CPU6502::Op_LSR },
            { Operation::ALR, AddressMode::Immediate, 2, &CPU6502::Op_ALR },
            { Operation::JMP, AddressMode::Absolute, 3, &CPU6502::Op_JMP },
            { Operation::EOR, AddressMode::Absolute, 3, &CPU6502::Op_EOR },
            { Operation::LSR, AddressMode::Absolute, 3, &CPU6502::Op_LSR },
            { Operation::SRE, AddressMode::Absolute, 3, &CPU6502::Op_SRE },
            // 50...5f       
            { Operation::BVC, AddressMode::Relative, 2, &CPU6502::Op_BVC },
            { Operation::EOR, AddressMode::IndirectY, 2, &CPU6502::Op_EOR },
            { Operation::KIL, AddressMode::Implied, 1, &CPU6502::Op_KIL },
            { Operation::SRE, AddressMode::IndirectY, 2, &CPU6502::Op_SRE },
            { Operation::NOP, AddressMode::ZeropageX, 2, &CPU6502::Op_NOPIllegal },
            { Operation::EOR, AddressMode::ZeropageX, 2, &CPU6502::Op_EOR },
            { Operation::LSR, AddressMode::ZeropageX, 2, &CPU6502::Op_LSR },
            { Operation::SRE, AddressMode::ZeropageX, 2, &CPU6502::Op_SRE },
            { Operation::CLI, AddressMode::Implied, 1, &CPU6502::Op_CLI },
            { Operation::EOR, AddressMode::AbsoluteY, 3, &CPU6502::Op_EOR },
            { Operation::NOP, AddressMode::Implied, 1, &CPU6502::Op_NOPIllegal },
            { Operation::SRE, AddressMode::AbsoluteY, 3, &CPU6502::Op_SRE },
            { Operation::NOP, AddressMode::AbsoluteX, 3, &CPU6502::Op_NOPIllegal },
            { Operation::EOR, AddressMode::AbsoluteX, 3, &CPU6502::Op_EOR },
            { Operation::LSR, AddressMode::AbsoluteX, 3, &CPU6502::Op_LSR },
            { Operation::SRE, AddressMode::AbsoluteX, 3, &CPU6502::Op_SRE },
            // 60...6f
            { Operation::RTS, AddressMode::Implied, 1, &CPU6502::Op_RTS },
            { Operation::ADC, AddressMode::IndirectX, 2, &CPU6502::Op_ADC },
            { Operation::KIL, AddressMode::Implied, 1, &CPU6502::Op_KIL },
            { Operation::RRA, AddressMode::IndirectX, 2, &CPU6502::Op_RRA },
            { Operation::NOP, AddressMode::Zeropage, 2, &CPU6502::Op_NOPIllegal },
            { Operation::ADC, AddressMode::Zeropage, 2, &CPU6502::Op_ADC },
            { Operation::ROR, AddressMode::Zeropage, 2, &CPU6502::Op_ROR },
            { Operation::RRA, AddressMode::Zeropage, 2, &CPU6502::Op_RRA },
            { Operation::PLA, AddressMode::Implied, 1, &CPU6502::Op_PLA },
            { Operation::ADC, AddressMode::Immediate, 2, &CPU6502::Op_ADC },
            { Operation::ROR, AddressMode::Accumulator, 1, &CPU6502::Op_ROR },
            { Operation::ARR, AddressMode::Immediate, 2, &CPU6502::Op_ARR },
            { Operation::JMP, AddressMode::Indirect, 3, &CPU6502::Op_JMP },
            { Operation::ADC, AddressMode::Absolute, 3, &CPU6502::Op_ADC },
            { Operation::ROR, AddressMode::Absolute, 3, &CPU6502::Op_ROR },
            { Operation::RRA, AddressMode::Absolute, 3, &CPU6502::Op_RRA },
            // 70...7f
            { Operation::BVS, AddressMode::Relative, 2, &CPU6502::Op_BVS },
            { Operation::ADC, AddressMode::IndirectY, 2, &CPU6502::Op_ADC },
            { Operation::KIL, AddressMode::Implied, 1, &CPU6502::Op_KIL },
            { Operation::RRA, AddressMode::IndirectY, 2, &CPU6502::Op_RRA },
            { Operation::NOP, AddressMode::ZeropageX, 2, &CPU6502::Op_NOPIllegal },
            { Operation::ADC, AddressMode::ZeropageX, 2, &CPU6502::Op_ADC },
            { Operation::ROR, AddressMode::ZeropageX, 2, &CPU6502::Op_ROR },
            { Operation::RRA, AddressMode::ZeropageX, 2, &CPU6502::Op_RRA },            
            { Operation::SEI, AddressMode::Implied, 1, &CPU6502::Op_SEI }, 
            { Operation::ADC, AddressMode::AbsoluteY, 3, &CPU6502::Op_ADC },
            { Operation::NOP, AddressMode::Implied, 1, &CPU6502::Op_NOPIllegal },
            { Operation::RRA, AddressMode::AbsoluteY, 3, &CPU6502::Op_RRA },
            { Operation::NOP, AddressMode::AbsoluteX, 3, &CPU6502::Op_NOPIllegal },
            { Operation::ADC, AddressMode::AbsoluteX, 3, &CPU6502::Op_ADC },
            { Operation::ROR, AddressMode::AbsoluteX, 3, &CPU6502::Op_ROR },
            { Operation::RRA, AddressMode::AbsoluteX, 3, &CPU6502::Op_RRA },
            // 80...8f
            { Operation::NOP, AddressMode::Immediate, 2, &CPU6502::Op_NOPIllegal },
            { Operation::STA, AddressMode::IndirectX, 2, &CPU6502::Op_STA },
            { Operation::NOP, AddressMode::Immediate, 2, &CPU6502::Op_NOPIllegal },
            { Operation::SAX, AddressMode::IndirectX, 2, &CPU6502::Op_SAX },
            { Operation::STY, AddressMode::Zeropage, 2, &CPU6502::Op_STY },
            { Operation::STA, AddressMode::Zeropage, 2, &CPU6502::Op_STA },
            { Operation::STX, AddressMode::Zeropage, 2, &CPU6502::Op_STX },
            { Operation::SAX, AddressMode::Zeropage, 2, &CPU6502::Op_SAX },
            { Operation::DEY, AddressMode::Implied, 1, &CPU6502::Op_DEY },
            { Operation::NOP, AddressMode::Immediate, 2, &CPU6502::Op_NOPIllegal },
            { Operation::TXA, AddressMode::Implied, 1, &CPU6502::Op_TXA }, 
            { Operation::ANE, AddressMode::Immediate, 2, &CPU6502::Op_ANE },
            { Operation::STY, AddressMode::Absolute, 3, &CPU6502::Op_STY },
            { Operation::STA, AddressMode::Absolute, 3, &CPU6502::Op_STA },
            { Operation::STX, AddressMode::Absolute, 3, &CPU6502::Op_STX },
            { Operation::SAX, AddressMode::Absolute, 3, &CPU6502::Op_SAX },
            // 90...9f
            { Operation::BCC, AddressMode::Relative, 2, &CPU6502::Op_BCC },
            { Operation::STA, AddressMode::IndirectY, 2, &CPU6502::Op_STA },
            { Operation::KIL, AddressMode::Implied, 1, &CPU6502::Op_KIL },
            { Operation::SHA, AddressMode::IndirectY, 2, &CPU6502::Op_SHA },     
            { Operation::STY, AddressMode::ZeropageY, 2, &CPU6502::Op_STY },
            { Operation::STA, AddressMode::ZeropageY, 2, &CPU6502::Op_STA },
            { Operation::STX, AddressMode::ZeropageY, 2, &CPU6502::Op_STX },
            { Operation::SAX, AddressMode::ZeropageY, 2, &CPU6502::Op_SAX },
            { Operation::TYA, AddressMode::Implied, 1, &CPU6502::Op_TYA },
            { Operation::STA, AddressMode::AbsoluteY, 3, &CPU6502::Op_STA },
            { Operation::TXS, AddressMode::Implied, 1, &CPU6502::Op_TXS }, 
            { Operation::TAS, AddressMode::AbsoluteY, 3, &CPU6502::Op_TAS }, 
            { Operation::SHY, AddressMode::AbsoluteX, 3, &CPU6502::Op_SHY }, 
            { Operation::STA, AddressMode::AbsoluteX, 3, &CPU6502::Op_STA },
            { Operation::SHX, AddressMode::AbsoluteY, 3, &CPU6502::Op_SHX }, 
            { Operation::SHA, AddressMode::AbsoluteY, 3, &CPU6502::Op_SHA }, 
            // a0...af
            { Operation::LDY, AddressMode::Immediate, 2, &CPU6502::Op_LDY },
            { Operation::LDA, AddressMode::IndirectX, 2, &CPU6502::Op_LDA },
            { Operation::LDX, AddressMode::Immediate, 2, &CPU6502::Op_LDX },
            { Operation::LAX, AddressMode::IndirectX, 2, &CPU6502::Op_LAX },
            { Operation::LDY, AddressMode::Zeropage, 2, &CPU6502::Op_LDY },
            { Operation::LDA, AddressMode::Zeropage, 2, &CPU6502::Op_LDA },
            { Operation::LDX, AddressMode::Zeropage, 2, &CPU6502::Op_LDX },
            { Operation::LAX, AddressMode::Zeropage, 2, &CPU6502::Op_LAX },
            { Operation::TAY, AddressMode::Implied, 1, &CPU6502::Op_TAY },
            { Operation::LDA, AddressMode::Immediate, 2, &CPU6502::Op_LDA },
            { Operation::TAX, AddressMode::Implied, 1, &CPU6502::Op_TAX },
            { Operation::LXA, AddressMode::Immediate, 2, &CPU6502::Op_LXA },
            { Operation::LDY, AddressMode::Absolute, 3, &CPU6502::Op_LDY },
            { Operation::LDA, AddressMode::Absolute, 3, &CPU6502::Op_LDA },
            { Operation::LDX, AddressMode::Absolute, 3, &CPU6502::Op_LDX },
            { Operation::LAX, AddressMode::Absolute, 3, &CPU6502::Op_LAX },
            // b0...bf
            { Operation::BCS, AddressMode::Relative, 2, &CPU6502::Op_BCS },
            { Operation::LDA, AddressMode::IndirectY, 2, &CPU6502::Op_LDA },
            { Operation::KIL, AddressMode::Implied, 1, &CPU6502::Op_KIL },
            { Operation::LAX, AddressMode::IndirectY, 2, &CPU6502::Op_LAX },
            { Operation::LDY, AddressMode::ZeropageX, 2, &CPU6502::Op_LDY },
            { Operation::LDA, AddressMode::ZeropageX, 2, &CPU6502::Op_LDA },
            { Operation::LDX, AddressMode::ZeropageY, 2, &CPU6502::Op_LDX },
            { Operation::LAX, AddressMode::ZeropageY, 2, &CPU6502::Op_LAX },
            { Operation::CLV, AddressMode::Implied, 1, &CPU6502::Op_CLV },
            { Operation::LDA, AddressMode::AbsoluteY, 3, &CPU6502::Op_LDA },
            { Operation::TSX, AddressMode::Implied, 1, &CPU6502::Op_TSX },
            { Operation::LAS, AddressMode::AbsoluteY, 3, &CPU6502::Op_LAS },
            { Operation::LDY, AddressMode::AbsoluteX, 3, &CPU6502::Op_LDY },
            { Operation::LDA, AddressMode::AbsoluteX, 3, &CPU6502::Op_LDA },
            { Operation::LDX, AddressMode::AbsoluteY, 3, &CPU6502::Op_LDX },
            { Operation::LAX, AddressMode::AbsoluteY, 3, &CPU6502::Op_LAX },
            // c0...cf
            { Operation::CPY, AddressMode::Immediate, 2, &CPU6502::Op_CPY },  
            { Operation::CMP, AddressMode::IndirectX, 2, &CPU6502::Op_CMP },
            { Operation::NOP, AddressMode::Immediate, 2, &CPU6502::Op_NOPIllegal },
            { Operation::DCP, AddressMode::IndirectX, 2, &CPU6502::Op_DCP },
            { Operation::CPY, AddressMode::Zeropage, 2, &CPU6502::Op_CPY },
            { Operation::CMP, AddressMode::Zeropage, 2, &CPU6502::Op_CMP },
            { Operation::DEC, AddressMode::Zeropage, 2, &CPU6502::Op_DEC },
            { Operation::DCP, AddressMode::Zeropage, 2, &CPU6502::Op_DCP },
            { Operation::INY, AddressMode::Implied, 1, &CPU6502::Op_INY },
            { Operation::CMP, AddressMode::Immediate, 2, &CPU6502::Op_CMP },
            { Operation::DEX, AddressMode::Implied, 1, &CPU6502::Op_DEX },
            { Operation::SBX, AddressMode::Immediate, 2, &CPU6502::Op_SBX },
            { Operation::CPY, AddressMode::Absolute, 3, &CPU6502::Op_CPY },
            { Operation::CMP, AddressMode::Absolute, 3, &CPU6502::Op_CMP },
            { Operation::DEC, AddressMode::Absolute, 3, &CPU6502::Op_DEC },
            { Operation::DCP, AddressMode::Absolute, 3, &CPU6502::Op_DCP }, 
            // d0...df
            { Operation::BNE, AddressMode::Relative, 2, &CPU6502::Op_BNE },
            { Operation::CMP, AddressMode::IndirectY, 2, &CPU6502::Op_CMP },
            { Operation::KIL, AddressMode::Implied, 1, &CPU6502::Op_KIL },
            { Operation::DCP, AddressMode::IndirectY, 2, &CPU6502::Op_DCP },
            { Operation::NOP, AddressMode::ZeropageX, 2, &CPU6502::Op_NOPIllegal },
            { Operation::CMP, AddressMode::ZeropageX, 2, &CPU6502::Op_CMP },
            { Operation::DEC, AddressMode::ZeropageX, 2, &CPU6502::Op_DEC },
            { Operation::DCP, AddressMode::ZeropageX, 2, &CPU6502::Op_DCP },
            { Operation::CLD, AddressMode::Implied, 1, &CPU6502::Op_CLD },
            { Operation::CMP, AddressMode::AbsoluteY, 3, &CPU6502::Op_CMP },
            { Operation::NOP, AddressMode::Implied, 1, &CPU6502::Op_NOPIllegal },
            { Operation::DCP, AddressMode::AbsoluteY, 3, &CPU6502::Op_DCP },
            { Operation::NOP, AddressMode::AbsoluteX, 3, &CPU6502::Op_NOPIllegal },
            { Operation::CMP, AddressMode::AbsoluteX, 3, &CPU6502::Op_CMP },
            { Operation::DEC, AddressMode::AbsoluteX, 3, &CPU6502::Op_DEC },
            { Operation::DCP, AddressMode::AbsoluteX, 3, &CPU6502::Op_DCP },
            // e0...ef
            { Operation::CPX, AddressMode::Immediate, 2, &CPU6502::Op_CPX },  
            { Operation::SBC, AddressMode::IndirectX, 2, &CPU6502::Op_SBC },
            { Operation::NOP, AddressMode::Immediate, 2, &CPU6502::Op_NOPIllegal },
            { Operation::ISC, AddressMode::IndirectX, 2, &CPU6502::Op_ISC },
            { Operation::CPX, AddressMode::Zeropage, 2, &CPU6502::Op_CPX },
            { Operation::SBC, AddressMode::Zeropage, 2, &CPU6502::Op_SBC },
            { Operation::INC, AddressMode::Zeropage, 2, &CPU6502::Op_INC },
            { Operation::ISC, AddressMode::Zeropage, 2, &CPU6502::Op_ISC },
            { Operation::INX, AddressMode::Implied, 1, &CPU6502::Op_INX },
            { Operation::SBC, AddressMode::Immediate, 2, &CPU6502::Op_SBC },
            { Operation::NOP, AddressMode::Implied, 1, &CPU6502::Op_NOP },     // legal nop
            { Operation::USBC, AddressMode::Immediate, 2, &CPU6502::Op_USBC },
            { Operation::CPX, AddressMode::Absolute, 3, &CPU6502::Op_CPX },
            { Operation::SBC, AddressMode::Absolute, 3, &CPU6502::Op_SBC },
            { Operation::INC, AddressMode::Absolute, 3, &CPU6502::Op_INC },
            { Operation::ISC, AddressMode::Absolute, 3, &CPU6502::Op_ISC },      
            // f0...ff...finally!
            { Operation::BEQ, AddressMode::Relative, 2, &CPU6502::Op_BEQ },  
            { Operation::SBC, AddressMode::IndirectY, 2, &CPU6502::Op_SBC },
            { Operation::KIL, AddressMode::Implied, 1, &CPU6502::Op_KIL },
            { Operation::ISC, AddressMode::IndirectY, 2, &CPU6502::Op_ISC },
            { Operation::NOP, AddressMode::ZeropageX, 2, &CPU6502::Op_NOPIllegal },
            { Operation::SBC, AddressMode::ZeropageX, 2, &CPU6502::Op_SBC },
            { Operation::INC, AddressMode::ZeropageX, 2, &CPU6502::Op_INC },
            { Operation::ISC, AddressMode::ZeropageX, 2, &CPU6502::Op_ISC },
            { Operation::SED, AddressMode::Implied, 1, &CPU6502::Op_SED },
            { Operation::SBC, AddressMode::AbsoluteY, 3, &CPU6502::Op_SBC },
            { Operation::NOP, AddressMode::Implied, 1, &CPU6502::Op_NOPIllegal },
            { Operation::ISC, AddressMode::AbsoluteY, 3, &CPU6502::Op_ISC },
            { Operation::NOP, AddressMode::AbsoluteX, 3, &CPU6502::Op_NOPIllegal },
            { Operation::SBC, AddressMode::AbsoluteX, 3, &CPU6502::Op_SBC },
            { Operation::INC, AddressMode::AbsoluteX, 3, &CPU6502::Op_INC },
            { Operation::ISC, AddressMode::AbsoluteX, 3, &CPU6502::Op_ISC },                    
        };
    };
}