#include <component/cpu/6502/6502.hpp>

namespace Motion
{
    void CPU6502::Op_ALR(CPU6502Instruction opcode) { }
    void CPU6502::Op_ANC(CPU6502Instruction opcode) { }
    void CPU6502::Op_ANC2(CPU6502Instruction opcode) { }
    void CPU6502::Op_ANE(CPU6502Instruction opcode) { }
    void CPU6502::Op_ARR(CPU6502Instruction opcode) { }
    void CPU6502::Op_DCP(CPU6502Instruction opcode) { }
    void CPU6502::Op_ISC(CPU6502Instruction opcode) { }
    void CPU6502::Op_LAS(CPU6502Instruction opcode) { }
    void CPU6502::Op_LAX(CPU6502Instruction opcode) { }
    void CPU6502::Op_LXA(CPU6502Instruction opcode) { }
    void CPU6502::Op_RLA(CPU6502Instruction opcode) { }
    void CPU6502::Op_RRA(CPU6502Instruction opcode) { }
    void CPU6502::Op_SAX(CPU6502Instruction opcode) { }
    void CPU6502::Op_SBX(CPU6502Instruction opcode) { }
    void CPU6502::Op_SHA(CPU6502Instruction opcode) { }
    void CPU6502::Op_SHX(CPU6502Instruction opcode) { }
    void CPU6502::Op_SHY(CPU6502Instruction opcode) { }
    void CPU6502::Op_SLO(CPU6502Instruction opcode) { }
    void CPU6502::Op_SRE(CPU6502Instruction opcode) { }
    void CPU6502::Op_TAS(CPU6502Instruction opcode) { }
    void CPU6502::Op_USBC(CPU6502Instruction opcode) { }
    void CPU6502::Op_NOPIllegal(CPU6502Instruction opcode) { }
    
    void CPU6502::Op_KIL(CPU6502Instruction opcode)
    {
        Logger::Log(LOG_PREFIX_6502, "CPU6502::Op_KIL: The 6502 hung itself. Goodbye, 6502!", LogChannels::Warning);
        killed = true; 
    }
}