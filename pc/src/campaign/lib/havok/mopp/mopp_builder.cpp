// mopp_builder.cpp -- hkMoppBuilder, which makes the program of a tree of boxes
//
// The names are invented.
#include "mopp_builder.h"

// VIEW: the end of hkMoppDefaultAssembler and both ends of hkMoppSplitter, which stand in files of their own. To be
// joined with mopp_assembler.h and mopp_splitter.h.
class hkMoppLocalAssembler : public hkMoppDefaultAssembler {
public:
    hkMoppLocalAssembler(const hkMoppAssemblerSettings& settings, hkMoppCodeWriter* writer, void* source); // 0x53d910
    virtual ~hkMoppLocalAssembler();                                                                     // 0x53c6e0
};
class hkMoppLocalSplitter : public hkMoppSplitter {
public:
    hkMoppLocalSplitter();          // 0x53f870
    virtual ~hkMoppLocalSplitter(); // 0x53f890
};

// VIEW: part of hkMoppCodeWriter, to be joined with mopp_code_writer.h.
class hkMoppCodeWriterRoom : public hkBaseObject {
public:
    int getCapacity() const { return m_capacity; }

    int m_capacity;
};

// Starts with the settings of a level.
hkMoppBuilder::hkMoppBuilder(int level) : m_splitterSettings(level), m_costSettings(level)
{
}

// Sets how the tree is split.
void hkMoppBuilder::setSplitterSettings(const hkMoppSplitterSettings& settings)
{
    static_cast<hkMoppSplitterSettings&>(m_splitterSettings) = settings;
}

// The room for the primitives with their copies, and for the two kinds of nodes.
int hkMoppBuilder::getBufferSize(hkMoppPrimitiveSupply* source) const
{
    return (source->getNumPrimitives() + m_splitterSettings.m_numFree) * sizeof(hkMoppPrimitive)
           + hkMoppSplitter::MAX_NODES * (sizeof(hkMoppInnerNode) + sizeof(hkMoppTerminalNode));
}

// Splits the primitives into a tree and writes its program.
hkMoppCode* hkMoppBuilder::build(hkMoppPrimitiveSupply* source, void* buffer, int bufferSize)
{
    int numPrimitives = source->getNumPrimitives() + m_splitterSettings.m_numFree;
    hkMoppCodeWriter writer(numPrimitives * 12);
    hkMoppDefaultCostFunction costFunction(m_costSettings);
    hkMoppLocalAssembler localAssembler(m_assemblerSettings, &writer, source);
    hkMoppAssembler* assembler = &localAssembler;

    int size = getBufferSize(source);
    void* memory;
    if (buffer && bufferSize >= size) {
        memory = buffer;
    } else {
        memory = hkMemoryInstance->allocate(size, HK_USE_MOPP);
    }
    hkMoppBuffers buffers;
    buffers.m_primitives = static_cast<hkMoppPrimitive*>(memory);
    buffers.m_innerNodes = reinterpret_cast<hkMoppInnerNode*>(buffers.m_primitives + numPrimitives);
    buffers.m_terminalNodes = reinterpret_cast<hkMoppTerminalNode*>(buffers.m_innerNodes + hkMoppSplitter::MAX_NODES);
    source->getPrimitives(buffers.m_primitives);

    hkMoppNode* root;
    {
        hkMoppLocalSplitter splitter;
        root = splitter.hkMoppSplitter::build(reinterpret_cast<hkMoppPrimitiveSource*>(source), &costFunction, assembler,
                                              m_splitterSettings, buffers);
        assembler->assemble(root, &splitter, 2 * hkMoppSplitter::MAX_NODES);
    }
    if (memory != buffer) {
        hkMemoryInstance->deallocate(memory);
    }
    m_root = root;

    for (int i = 0; i < hkMoppCode::PROGRAM_START; i++) {
        writer.add(0);
    }
    hkMoppCode* code = reinterpret_cast<hkMoppCode*>(writer.takeCode());
    code->m_size = reinterpret_cast<const hkMoppCodeWriterRoom&>(writer).getCapacity();
    code->m_numReferences = 1;
    code->unk_10[0] = 0xff;
    assembler->findScale(root, code->m_offset);
    return code;
}
