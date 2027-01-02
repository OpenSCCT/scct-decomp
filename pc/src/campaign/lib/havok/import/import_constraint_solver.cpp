// import_constraint_solver.cpp -- reads the constraints of a subspace from a Havok 1 .hke file
//
// The names of the functions are invented.
#include "../rigid_body.h"
#include "import_constraints.h"
#include "import_subspace.h"
#include "import_world.h"

// Looks for a constraint by its name.
hkImportConstraint* hkImportConstraintSolver::findConstraint(const char* name) const
{
    for (hkImportConstraint* const* it = m_constraints.begin(); it < m_constraints.end(); it++) {
        if (hkString::compare((*it)->getNameText(), name) == 0) {
            return *it;
        }
    }
    return 0;
}

// Reads the constraints and puts them into the world.
void hkImportConstraintSolver::read(hkImportStream& stream, hkImportLog& log)
{
    stream >> m_text;
    setName(m_text);
    log.enterSection("FAST CONSTRAINT SOLVER", m_name);
    stream >> m_token;
    while (m_token == "BEGIN_CONSTRAINT") {
        stream >> m_token;
        hkImportConstraint* constraint = hkConstraintImporterList::getInstance()->create(m_token,
            this, log);
        if (!constraint) {
            char message[200];
            hkString::sprintf(message, "Import of constraint type: %s unsupported in Havok 2.",
                m_token.getText());
            skipSection(message, stream, "END_CONSTRAINT", log, false);
            stream >> m_token;
            continue;
        }
        constraint->read(stream, log);
        if (!constraint->getConstraint()) {
            delete constraint;
        } else {
            hkConstraint* havokConstraint = constraint->getConstraint();
            if (havokConstraint->getBodyA()->isFixed() && havokConstraint->getBodyB()->isFixed()) {
                char message[200];
                hkString::sprintf(message,
                    "Constraint %s will be ignored since it constrains two fixed objects",
                    constraint->getNameText());
                log.addMessage(message);
                delete constraint;
            } else {
                m_constraints.pushBack(constraint);
                if (constraint->isBreakable()) {
                    m_subspace->getWorld()->getHavokWorld()->addConstraint(constraint->getBreakableConstraint());
                } else {
                    m_subspace->getWorld()->getHavokWorld()->addConstraint(constraint->getConstraint());
                }
            }
        }
        stream >> m_token;
    }
    if (m_token != "RB_COLLECTION") {
        hkImportError("Unexpected token. RB_COLLECTION was expected");
    }
    stream >> m_text;
    if (stream.getVersion() >= 1340) {
        hkReal threshold;
        stream.expect("DEACTIVATION_THRESHOLD");
        stream >> threshold;
    }
    stream.expect("END_ACTION");
    log.leaveSection();
}

// Constructor.
hkImportConstraintSolver::hkImportConstraintSolver(hkImportSubspace* subspace) : hkImportAction(subspace)
{
    makeName();
    s_count++;
}

// The solver has no action of its own.
hkAction* hkImportConstraintSolver::getAction() const
{
    return 0;
}

// What the file calls the object.
const char* hkImportConstraintSolver::getTypeName() const
{
    return "FastConstraintSolver";
}

// How many there were so far.
int hkImportConstraintSolver::getCount() const
{
    return s_count;
}

// Destructor.
hkImportConstraintSolver::~hkImportConstraintSolver()
{
    for (hkImportConstraint** it = m_constraints.begin(); it < m_constraints.end(); it++) {
        delete *it;
    }
}

typedef hkActionImporterOf<hkImportConstraintSolver> hkConstraintSolverImporter;

// Makes the reader when the type is its own.
hkImportAction* hkConstraintSolverImporter::create(
    const hkImportToken& type, hkImportSubspace* subspace, hkImportLog& log)
{
    if (type == "FastConstraintSolver") {
        return new hkImportConstraintSolver(subspace);
    }
    return 0;
}
