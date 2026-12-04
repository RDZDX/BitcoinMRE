#ifndef __MRE_EVENTS__
#define __MRE_EVENTS__

#include "vmsys.h"
#include "vmio.h"
#include "vmgraph.h"
#include "vmchset.h"
#include "vmstdlib.h"
#include "vmche.h"
#include "ResID.h"
#include "vm4res.h"
//#include "vmlog.h"

#include "share.h"
#include "mre_menu.h"

void handle_sysevt (VMINT message, VMINT param);
void handle_keyevt (VMINT event, VMINT keycode);
//void handle_penevt (VMINT event, VMINT x, VMINT y);

#endif // __MRE_EVENTS__
