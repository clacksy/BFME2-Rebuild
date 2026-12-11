// Portions derived from Command & Conquer Generals and Command & Conquer Generals Zero Hour, (c) Electronic Arts Inc., GPL-3.0-or-later; see LICENSE and NOTICE.
// SubsystemSlot.h: the holder GameEngine::init registers with every subsystem,
// and Zero Hour's initSubsystem helper that creates it.
#pragma once
#include "Common/AsciiString.h"
#include "Common/SubsystemInterfaceList.h"

class Xfer;

// Every slot shares this base: one vtable with a single deleting destructor.
// Each ~SubsystemSlot<T> reinstalls it as its last store, so the destructor is
// not trivial and is inlined there. The name is ours; retail does not name it.
class SubsystemSlotBase
{
public:
	virtual ~SubsystemSlotBase() {}
};

// One instantiation per subsystem type: each installs its own vtable. The slot
// owns its subsystem, deleting it through the global it was stored in and then
// clearing that global. Retail calls the global operator delete here.
template<class SUBSYSTEM>
class SubsystemSlot : public SubsystemSlotBase
{
public:
	SubsystemSlot(SUBSYSTEM **slot) : m_slot(slot) {}
	virtual ~SubsystemSlot()
	{
		::delete *m_slot;
		*m_slot = 0;
	}

	SUBSYSTEM **m_slot;
};

// Stores the subsystem in its global, then hands it and a new slot for that
// global to the subsystem list, which names it, initialises it and loads its INI files.
template<class SUBSYSTEM>
void initSubsystem(SUBSYSTEM *&sysref, AsciiString name, SUBSYSTEM *sys, Xfer *pXfer,
				   const char *path1 = 0, const char *path2 = 0, const char *dirpath = 0)
{
	sysref = sys;
	TheSubsystemList->initSubsystem(sys, new SubsystemSlot<SUBSYSTEM>(&sysref), path1, path2, dirpath, pXfer, name);
}
