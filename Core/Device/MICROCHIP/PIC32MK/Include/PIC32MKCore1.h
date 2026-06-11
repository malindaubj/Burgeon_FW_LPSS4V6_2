#ifndef _PIC32MKCORE_H_
#define _PIC32MKCORE_H_

#if defined(__32MK0512GPD100__)
#include "p32mk0512gpd100.h"
#elif defined(__32MK0512GPE100__)
#include "p32mk0512gpe100.h"
#elif defined(__32MK0512GPK100__)
#include "p32mk0512gpk100.h"
#elif defined(__32MK0512MCF100__)
#include "p32mk0512mcf100.h"
#elif defined(__32MK0512MCM100__)
#include "p32mk0512mcm100.h"
#elif defined(__32MK1024GPD100__)
#include "p32mk1024gpd100.h"
#elif defined(__32MK1024GPE100__)
#include "p32mk1024gpe100.h"
#elif defined(__32MK1024GPK100__)
#include "p32mk1024gpk100.h"
#elif defined(__32MK1024MCF100__)
#include "p32mk1024mcf100.h"
#elif defined(__32MX340F512H__)
#include <proc/p32mx340f512h.h>
#elif defined(__p32MK1024MCM100__)
#include "p32mk1024mcm100.h"
#else
#error Unknown processor!
#endif

#endif  

