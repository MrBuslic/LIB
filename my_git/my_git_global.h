#ifndef MYGIT_GLOBAL_H
#define MYGIT_GLOBAL_H

#include <QtCore/qglobal.h>

#ifdef MYGIT_LIB
# define MYGIT_EXPORT Q_DECL_EXPORT
#else
# define MYGIT_EXPORT Q_DECL_IMPORT
#endif

#endif // MYGIT_GLOBAL_H
