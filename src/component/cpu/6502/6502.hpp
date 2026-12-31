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
        void Tick() override;

        CPU6502Type type = CPU6502Type::NMOS; 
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
            // INDEX IS OPCODE! 00...0f
            { Operation::BRK, AddressMode::Implied, &CPU6502::Op_BRK },
            { Operation::ORA, AddressMode::IndirectX, &CPU6502::Op_ORA },
            { Operation::KIL, AddressMode::Implied, &CPU6502::Op_CRASH },
            { Operation::SLO, AddressMode::IndirectX, &CPU6502::Op_SLO }, 
            { Operation::NOP, AddressMode::Zeropage, &CPU6502::Op_NOPIllegal }, 
            { Operation::ORA, AddressMode::Zeropage, &CPU6502::Op_ORA }, 
            { Operation::ASL, AddressMode::Zeropage, &CPU6502::Op_ASL }, 
            { Operation::SLO, AddressMode::Zeropage, &CPU6502::Op_SLO }, 
            { Operation::PHP, AddressMode::Implied, &CPU6502::Op_PHP }, 
            { Operation::ORA, AddressMode::Immediate, &CPU6502::Op_ORA }, 
            // 10...1f
            { Operation::ASL, AddressMode::Accumulator, &CPU6502::Op_ASL }, 
            { Operation::ANC, AddressMode::Immediate, &CPU6502::Op_ANC },
            { Operation::NOP, AddressMode::Absolute, &CPU6502::Op_NOPIllegal },
            { Operation::ORA, AddressMode::Absolute, &CPU6502::Op_ORA }, 
            { Operation::ASL, AddressMode::Absolute, &CPU6502::Op_ASL },         
            { Operation::SLO, AddressMode::Absolute, &CPU6502::Op_SLO }, 
            { Operation::BPL, AddressMode::Relative, &CPU6502::Op_BPL },
            { Operation::ORA, AddressMode::IndirectY, &CPU6502::Op_ORA },
            { Operation::KIL, AddressMode::Implied, &CPU6502::Op_CRASH },
            { Operation::SLO, AddressMode::IndirectY, &CPU6502::Op_SLO }, 
            { Operation::NOP, AddressMode::ZeropageX, &CPU6502::Op_NOPIllegal }, 
            { Operation::ORA, AddressMode::ZeropageX, &CPU6502::Op_ORA }, 
            { Operation::ASL, AddressMode::ZeropageX, &CPU6502::Op_ASL }, 
            { Operation::SLO, AddressMode::ZeropageX, &CPU6502::Op_SLO }, 
            { Operation::CLC, AddressMode::Implied, &CPU6502::Op_CLC },
            { Operation::ORA, AddressMode::AbsoluteY, &CPU6502::Op_ORA }, 
            { Operation::NOP, AddressMode::Implied, &CPU6502::Op_NOPIllegal }, 
            { Operation::SLO, AddressMode::AbsoluteY, &CPU6502::Op_SLO }, 
            { Operation::NOP, AddressMode::AbsoluteX, &CPU6502::Op_NOPIllegal }, 
            { Operation::ORA, AddressMode::AbsoluteX, &CPU6502::Op_ORA }, 
            { Operation::ASL, AddressMode::AbsoluteX, &CPU6502::Op_ASL }, 
            { Operation::SLO, AddressMode::AbsoluteX, &CPU6502::Op_SLO }, 
            // 20...2f
            { Operation::JSR, AddressMode::Absolute, &CPU6502::Op_JSR },
            { Operation::ORA, AddressMode::IndirectY, &CPU6502::Op_ORA }, 
            { Operation::KIL, AddressMode::Implied, &CPU6502::Op_CRASH },
            { Operation::RLA, AddressMode::IndirectX, &CPU6502::Op_RLA },
            { Operation::BIT, AddressMode::Zeropage, &CPU6502::Op_BIT },
            { Operation::AND, AddressMode::Zeropage, &CPU6502::Op_AND },
            { Operation::ROL, AddressMode::Zeropage, &CPU6502::Op_ROL },
            { Operation::RLA, AddressMode::Zeropage, &CPU6502::Op_RLA },
            { Operation::PLP, AddressMode::Implied, &CPU6502::Op_PLP },
            { Operation::AND, AddressMode::Immediate, &CPU6502::Op_AND },
            { Operation::ROL, AddressMode::Accumulator, &CPU6502::Op_ROL },
            { Operation::ANC, AddressMode::Immediate, &CPU6502::Op_ANC },
            { Operation::BIT, AddressMode::Absolute, &CPU6502::Op_BIT },
            { Operation::AND, AddressMode::Absolute, &CPU6502::Op_AND },
            { Operation::ROL, AddressMode::Absolute, &CPU6502::Op_ROL },
            { Operation::RLA, AddressMode::Absolute, &CPU6502::Op_RLA },
            // 30...3f
            { Operation::BMI, AddressMode::Relative, &CPU6502::Op_BMI },
            { Operation::AND, AddressMode::IndirectY, &CPU6502::Op_AND },
            { Operation::KIL, AddressMode::Implied, &CPU6502::Op_CRASH },
            { Operation::RLA, AddressMode::IndirectX, &CPU6502::Op_RLA },
            { Operation::NOP, AddressMode::ZeropageX, &CPU6502::Op_NOPIllegal }, 
            { Operation::AND, AddressMode::ZeropageX, &CPU6502::Op_AND },
            { Operation::ROL, AddressMode::ZeropageX, &CPU6502::Op_ROL },
            { Operation::RLA, AddressMode::ZeropageX, &CPU6502::Op_RLA },
            { Operation::SEC, AddressMode::Implied, &CPU6502::Op_SEC },
            { Operation::AND, AddressMode::AbsoluteY, &CPU6502::Op_AND },
            { Operation::NOP, AddressMode::Implied, &CPU6502::Op_NOPIllegal },
            { Operation::RLA, AddressMode::AbsoluteY, &CPU6502::Op_RLA },
            { Operation::NOP, AddressMode::AbsoluteX, &CPU6502::Op_NOPIllegal },
            { Operation::AND, AddressMode::AbsoluteX, &CPU6502::Op_AND },
            { Operation::ROL, AddressMode::AbsoluteX, &CPU6502::Op_ROL },
            { Operation::RLA, AddressMode::AbsoluteX, &CPU6502::Op_RLA },
            // 40...4f
            { Operation::RTI, AddressMode::Implied, &CPU6502::Op_RTI },
            { Operation::EOR, AddressMode::IndirectX, &CPU6502::Op_EOR },
            { Operation::KIL, AddressMode::Implied, &CPU6502::Op_CRASH },
            { Operation::SRE, AddressMode::IndirectX, &CPU6502::Op_SRE },
            { Operation::NOP, AddressMode::Zeropage, &CPU6502::Op_NOPIllegal },
            { Operation::EOR, AddressMode::Zeropage, &CPU6502::Op_EOR },
            { Operation::LSR, AddressMode::Zeropage, &CPU6502::Op_LSR },
            { Operation::SRE, AddressMode::Zeropage, &CPU6502::Op_SRE },
            { Operation::PHA, AddressMode::Implied, &CPU6502::Op_PHA },
            { Operation::EOR, AddressMode::Immediate, &CPU6502::Op_EOR },
            { Operation::LSR, AddressMode::Accumulator, &CPU6502::Op_LSR },
            { Operation::ALR, AddressMode::Immediate, &CPU6502::Op_ALR },
            { Operation::JMP, AddressMode::Absolute, &CPU6502::Op_JMP },
            { Operation::EOR, AddressMode::Absolute, &CPU6502::Op_EOR },
            { Operation::LSR, AddressMode::Absolute, &CPU6502::Op_LSR },
            { Operation::SRE, AddressMode::Absolute, &CPU6502::Op_SRE },
            // 50...5f       
            { Operation::BVC, AddressMode::Relative, &CPU6502::Op_BVC },
            { Operation::EOR, AddressMode::IndirectY, &CPU6502::Op_EOR },
            { Operation::KIL, AddressMode::Implied, &CPU6502::Op_CRASH },
            { Operation::SRE, AddressMode::IndirectY, &CPU6502::Op_SRE },
            { Operation::NOP, AddressMode::ZeropageX, &CPU6502::Op_NOPIllegal },
            { Operation::EOR, AddressMode::ZeropageX, &CPU6502::Op_EOR },
            { Operation::LSR, AddressMode::ZeropageX, &CPU6502::Op_LSR },
            { Operation::SRE, AddressMode::ZeropageX, &CPU6502::Op_SRE },
            { Operation::CLI, AddressMode::Implied, &CPU6502::Op_CLI },
            { Operation::EOR, AddressMode::AbsoluteY, &CPU6502::Op_EOR },
            { Operation::NOP, AddressMode::Implied, &CPU6502::Op_NOPIllegal },
            { Operation::SRE, AddressMode::AbsoluteY, &CPU6502::Op_SRE },
            { Operation::NOP, AddressMode::AbsoluteX, &CPU6502::Op_NOPIllegal },
            { Operation::EOR, AddressMode::AbsoluteX, &CPU6502::Op_EOR },
            { Operation::LSR, AddressMode::AbsoluteX, &CPU6502::Op_LSR },
            { Operation::SRE, AddressMode::AbsoluteX, &CPU6502::Op_SRE },
            // 60...6f
            { Operation::RTS, AddressMode::Implied, &CPU6502::Op_RTS },
            { Operation::ADC, AddressMode::Indirect, &CPU6502::Op_ADC },
            { Operation::KIL, AddressMode::Implied, &CPU6502::Op_CRASH },
            { Operation::RRA, AddressMode::IndirectX, &CPU6502::Op_RRA },
            { Operation::NOP, AddressMode::Zeropage, &CPU6502::Op_NOPIllegal },
            { Operation::ADC, AddressMode::Zeropage, &CPU6502::Op_ADC },
            { Operation::ROR, AddressMode::Zeropage, &CPU6502::Op_ROR },
            { Operation::RRA, AddressMode::Zeropage, &CPU6502::Op_RRA },
            { Operation::PLA, AddressMode::Implied, &CPU6502::Op_PLA },
            { Operation::ADC, AddressMode::Immediate, &CPU6502::Op_ADC },
            { Operation::ROR, AddressMode::Accumulator, &CPU6502::Op_ROR },
            { Operation::ARR, AddressMode::Immediate, &CPU6502::Op_ARR },
            { Operation::JMP, AddressMode::Indirect, &CPU6502::Op_JMP },
            { Operation::ADC, AddressMode::Absolute, &CPU6502::Op_ADC },
            { Operation::ROR, AddressMode::Absolute, &CPU6502::Op_ROR },
            { Operation::RRA, AddressMode::Absolute, &CPU6502::Op_RRA },
            // 70...7f
            { Operation::BVS, AddressMode::Relative, &CPU6502::Op_BVS },
            { Operation::ADC, AddressMode::IndirectY, &CPU6502::Op_ADC },
            { Operation::KIL, AddressMode::Implied, &CPU6502::Op_CRASH },
            { Operation::RRA, AddressMode::IndirectY, &CPU6502::Op_RRA },
            { Operation::NOP, AddressMode::ZeropageX, &CPU6502::Op_NOPIllegal },
            { Operation::ADC, AddressMode::ZeropageX, &CPU6502::Op_ADC },
            { Operation::ROR, AddressMode::ZeropageX, &CPU6502::Op_ROR },
            { Operation::RRA, AddressMode::ZeropageX, &CPU6502::Op_RRA },            
            { Operation::SEI, AddressMode::Implied, &CPU6502::Op_SEI }, 
            { Operation::ADC, AddressMode::AbsoluteY, &CPU6502::Op_ADC },
            { Operation::NOP, AddressMode::Implied, &CPU6502::Op_NOPIllegal },
            { Operation::RRA, AddressMode::AbsoluteY, &CPU6502::Op_RRA },
            { Operation::NOP, AddressMode::AbsoluteX, &CPU6502::Op_NOPIllegal },
            { Operation::ADC, AddressMode::AbsoluteX, &CPU6502::Op_ADC },
            { Operation::ROR, AddressMode::AbsoluteX, &CPU6502::Op_ROR },
            { Operation::RRA, AddressMode::AbsoluteX, &CPU6502::Op_RRA },
            // 80...8f
            { Operation::NOP, AddressMode::Immediate, &CPU6502::Op_NOPIllegal },
            { Operation::STA, AddressMode::IndirectX, &CPU6502::Op_STA },
            { Operation::NOP, AddressMode::Immediate, &CPU6502::Op_NOPIllegal },
            { Operation::SAX, AddressMode::IndirectX, &CPU6502::Op_SAX },
            { Operation::STY, AddressMode::Zeropage, &CPU6502::Op_STY },
            { Operation::STA, AddressMode::Zeropage, &CPU6502::Op_STA },
            { Operation::STX, AddressMode::Zeropage, &CPU6502::Op_STX },
            { Operation::SAX, AddressMode::Zeropage, &CPU6502::Op_SAX },
            { Operation::DEY, AddressMode::Implied, &CPU6502::Op_DEY },
            { Operation::NOP, AddressMode::Immediate, &CPU6502::Op_NOPIllegal },
            { Operation::TXA, AddressMode::Implied, &CPU6502::Op_TXA }, 
            { Operation::ANE, AddressMode::Immediate, &CPU6502::Op_ANE },
            { Operation::STY, AddressMode::Absolute, &CPU6502::Op_STY },
            { Operation::STA, AddressMode::Absolute, &CPU6502::Op_STA },
            { Operation::STX, AddressMode::Absolute, &CPU6502::Op_STX },
            { Operation::SAX, AddressMode::Absolute, &CPU6502::Op_SAX },
            // 90...9f
            { Operation::BCC, AddressMode::Relative, &CPU6502::Op_BCC },
            { Operation::STA, AddressMode::IndirectY, &CPU6502::Op_STA },
            { Operation::KIL, AddressMode::Implied, &CPU6502::Op_CRASH },
            { Operation::SHA, AddressMode::IndirectY, &CPU6502::Op_SHA },     
            { Operation::STY, AddressMode::ZeropageY, &CPU6502::Op_STY },
            { Operation::STA, AddressMode::ZeropageY, &CPU6502::Op_STA },
            { Operation::STX, AddressMode::ZeropageY, &CPU6502::Op_STX },
            { Operation::SAX, AddressMode::ZeropageY, &CPU6502::Op_SAX },
            { Operation::TYA, AddressMode::Implied, &CPU6502::Op_TYA },
            { Operation::STA, AddressMode::AbsoluteY, &CPU6502::Op_STA },
            { Operation::TXS, AddressMode::Implied, &CPU6502::Op_TXS }, 
            { Operation::TAS, AddressMode::AbsoluteY, &CPU6502::Op_TAS }, 
            { Operation::SHY, AddressMode::AbsoluteX, &CPU6502::Op_SHY }, 
            { Operation::STA, AddressMode::AbsoluteX, &CPU6502::Op_STA },
            { Operation::SHX, AddressMode::AbsoluteY, &CPU6502::Op_SHX }, 
            { Operation::SHA, AddressMode::AbsoluteY, &CPU6502::Op_SHA }, 
            // a0...af
            { Operation::LDY, AddressMode::Immediate, &CPU6502::Op_LDY },
            { Operation::LDA, AddressMode::IndirectX, &CPU6502::Op_LDA },
            { Operation::LDX, AddressMode::Immediate, &CPU6502::Op_LDX },
            { Operation::LAX, AddressMode::IndirectX, &CPU6502::Op_LAX },
            { Operation::LDY, AddressMode::Zeropage, &CPU6502::Op_LDY },
            { Operation::LDA, AddressMode::Zeropage, &CPU6502::Op_LDA },
            { Operation::LDX, AddressMode::Zeropage, &CPU6502::Op_LDX },
            { Operation::LAX, AddressMode::Zeropage, &CPU6502::Op_LAX },
            { Operation::TAY, AddressMode::Implied, &CPU6502::Op_TAY },
            { Operation::LDA, AddressMode::Immediate, &CPU6502::Op_LDA },
            { Operation::TAX, AddressMode::Implied, &CPU6502::Op_TAX },
            { Operation::LXA, AddressMode::Immediate, &CPU6502::Op_LXA },
            { Operation::LDY, AddressMode::Absolute, &CPU6502::Op_LDY },
            { Operation::LDA, AddressMode::Absolute, &CPU6502::Op_LDA },
            { Operation::LDX, AddressMode::Absolute, &CPU6502::Op_LDX },
            { Operation::LAX, AddressMode::Absolute, &CPU6502::Op_LAX },
            // b0...bf
            { Operation::BCS, AddressMode::Relative, &CPU6502::Op_BCS },
            { Operation::LDA, AddressMode::IndirectY, &CPU6502::Op_LDA },
            { Operation::KIL, AddressMode::Implied, &CPU6502::Op_CRASH },
            { Operation::LAX, AddressMode::IndirectY, &CPU6502::Op_LAX },
            { Operation::LDY, AddressMode::ZeropageX, &CPU6502::Op_LDY },
            { Operation::LDA, AddressMode::ZeropageX, &CPU6502::Op_LDA },
            { Operation::LDX, AddressMode::ZeropageY, &CPU6502::Op_LDX },
            { Operation::LAX, AddressMode::ZeropageY, &CPU6502::Op_LAX },
            { Operation::CLV, AddressMode::Implied, &CPU6502::Op_CLV },
            { Operation::LDA, AddressMode::AbsoluteY, &CPU6502::Op_LDA },
            { Operation::TSX, AddressMode::Implied, &CPU6502::Op_TSX },
            { Operation::LAS, AddressMode::AbsoluteY, &CPU6502::Op_LAS },
            { Operation::LDY, AddressMode::AbsoluteX, &CPU6502::Op_LDY },
            { Operation::LDA, AddressMode::AbsoluteX, &CPU6502::Op_LDA },
            { Operation::LDX, AddressMode::AbsoluteY, &CPU6502::Op_LDX },
            { Operation::LAX, AddressMode::AbsoluteY, &CPU6502::Op_LAX },
            // c0...cf
            { Operation::CPY, AddressMode::Immediate, &CPU6502::Op_CPY },  
            { Operation::CMP, AddressMode::IndirectX, &CPU6502::Op_CMP },
            { Operation::NOP, AddressMode::Immediate, &CPU6502::Op_NOPIllegal },
            { Operation::DCP, AddressMode::IndirectX, &CPU6502::Op_DCP },
            { Operation::CPY, AddressMode::Zeropage, &CPU6502::Op_CPY },
            { Operation::CMP, AddressMode::Zeropage, &CPU6502::Op_CMP },
            { Operation::DEC, AddressMode::Zeropage, &CPU6502::Op_DEC },
            { Operation::DCP, AddressMode::Zeropage, &CPU6502::Op_DCP },
            { Operation::INY, AddressMode::Implied, &CPU6502::Op_INY },
            { Operation::CMP, AddressMode::Immediate, &CPU6502::Op_CMP },
            { Operation::DEX, AddressMode::Implied, &CPU6502::Op_DEX },
            { Operation::SBX, AddressMode::Immediate, &CPU6502::Op_SBX },
            { Operation::CPY, AddressMode::Absolute, &CPU6502::Op_CPY },
            { Operation::CMP, AddressMode::Absolute, &CPU6502::Op_CMP },
            { Operation::DEC, AddressMode::Absolute, &CPU6502::Op_DEC },
            { Operation::DCP, AddressMode::Absolute, &CPU6502::Op_DCP }, 
            // d0...df
            { Operation::BNE, AddressMode::Relative, &CPU6502::Op_BNE },
            { Operation::CMP, AddressMode::IndirectY, &CPU6502::Op_CMP },
            { Operation::KIL, AddressMode::Implied, &CPU6502::Op_CRASH },
            { Operation::DCP, AddressMode::IndirectY, &CPU6502::Op_DCP },
            { Operation::NOP, AddressMode::ZeropageX, &CPU6502::Op_NOPIllegal },
            { Operation::CMP, AddressMode::ZeropageX, &CPU6502::Op_CMP },
            { Operation::DEC, AddressMode::ZeropageX, &CPU6502::Op_DEC },
            { Operation::DCP, AddressMode::ZeropageX, &CPU6502::Op_DCP },
            { Operation::CLD, AddressMode::Implied, &CPU6502::Op_CLD },
            { Operation::CMP, AddressMode::AbsoluteY, &CPU6502::Op_CMP },
            { Operation::NOP, AddressMode::Implied, &CPU6502::Op_NOPIllegal },
            { Operation::DCP, AddressMode::AbsoluteY, &CPU6502::Op_DCP },
            { Operation::NOP, AddressMode::AbsoluteX, &CPU6502::Op_NOPIllegal },
            { Operation::CMP, AddressMode::AbsoluteX, &CPU6502::Op_CMP },
            { Operation::DEC, AddressMode::AbsoluteX, &CPU6502::Op_DEC },
            { Operation::DCP, AddressMode::AbsoluteX, &CPU6502::Op_DCP },
            // e0...ef
            { Operation::CPX, AddressMode::Immediate, &CPU6502::Op_CPX },  
            { Operation::SBC, AddressMode::IndirectX, &CPU6502::Op_SBC },
            { Operation::NOP, AddressMode::Immediate, &CPU6502::Op_NOPIllegal },
            { Operation::ISC, AddressMode::IndirectX, &CPU6502::Op_ISC },
            { Operation::CPX, AddressMode::Zeropage, &CPU6502::Op_CPX },
            { Operation::SBC, AddressMode::Zeropage, &CPU6502::Op_SBC },
            { Operation::INC, AddressMode::Zeropage, &CPU6502::Op_INC },
            { Operation::ISC, AddressMode::Zeropage, &CPU6502::Op_ISC },
            { Operation::INX, AddressMode::Implied, &CPU6502::Op_INX },
            { Operation::SBC, AddressMode::Immediate, &CPU6502::Op_SBC },
            { Operation::NOP, AddressMode::Implied, &CPU6502::Op_NOP },     // legal nop
            { Operation::USBC, AddressMode::Immediate, &CPU6502::Op_USBC },
            { Operation::CPX, AddressMode::Absolute, &CPU6502::Op_CPX },
            { Operation::SBC, AddressMode::Absolute, &CPU6502::Op_SBC },
            { Operation::INC, AddressMode::Absolute, &CPU6502::Op_INC },
            { Operation::ISC, AddressMode::Absolute, &CPU6502::Op_ISC },      
            // f0...ff...finally!
            { Operation::BEQ, AddressMode::Relative, &CPU6502::Op_BEQ },  
            { Operation::SBC, AddressMode::IndirectY, &CPU6502::Op_SBC },
            { Operation::KIL, AddressMode::Implied, &CPU6502::Op_CRASH },
            { Operation::ISC, AddressMode::IndirectY, &CPU6502::Op_ISC },
            { Operation::CPX, AddressMode::ZeropageX, &CPU6502::Op_CPX },
            { Operation::SBC, AddressMode::ZeropageX, &CPU6502::Op_SBC },
            { Operation::INC, AddressMode::ZeropageX, &CPU6502::Op_INC },
            { Operation::ISC, AddressMode::ZeropageX, &CPU6502::Op_ISC },
            { Operation::SED, AddressMode::Implied, &CPU6502::Op_SED },
            { Operation::SBC, AddressMode::AbsoluteY, &CPU6502::Op_SBC },
            { Operation::NOP, AddressMode::Implied, &CPU6502::Op_NOPIllegal },     // legal nop
            { Operation::ISC, AddressMode::AbsoluteY, &CPU6502::Op_ISC },
            { Operation::NOP, AddressMode::AbsoluteX, &CPU6502::Op_NOPIllegal },
            { Operation::SBC, AddressMode::AbsoluteX, &CPU6502::Op_SBC },
            { Operation::INC, AddressMode::AbsoluteX, &CPU6502::Op_INC },
            { Operation::ISC, AddressMode::AbsoluteX, &CPU6502::Op_ISC },                    
        };
    };
}