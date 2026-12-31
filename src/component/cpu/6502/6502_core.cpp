#include <component/cpu/6502/6502.hpp>

namespace Motion
{
    void CPU6502::Start()
    {
        
    }
    
    void CPU6502::Reset()
    {
        pc = Read16(CPU6502_INITIAL_RESET_VECTOR);
    
        if (killed)
            Logger::Log(LOG_PREFIX_6502, "CPU6502::Reset called after KIL opcode. Freed 6502 from noose...!", LogChannels::Debug);

        killed = false;

    }

    void CPU6502::Tick()
    {
        if (killed) // KIL executed, its over
            return; 

        // TODO: cycle counting, clock speed, etc
        auto instruction = instructions[Read8(pc)];

        (this->*instruction.ptr)(instruction);  // HEY! HO! Let's GO!
        pc += instruction.sizeBytes;            //should wrap
    }
}