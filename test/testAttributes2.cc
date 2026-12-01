// -*- C++ -*-
//
// This file is part of HepMC
// Copyright (C) 2014-2026 The HepMC collaboration (see AUTHORS for details)
//
// -- Purpose: Verifies attribute serialization.
//
#include "HepMC3/GenHeavyIon.h"
#include "HepMC3/GenPdfInfo.h"
#include "HepMC3/GenCrossSection.h"
using namespace HepMC3;
int main()
{
    std::string foo;
    GenCrossSection C;
    C.from_string(foo);
    C.from_string("10.0 1.0");
    GenPdfInfo P;
    P.from_string(foo);
    GenHeavyIon H;
    H.from_string(foo);
    LongDoubleAttribute LDA;
    LDA.from_string(foo);
    ULongLongAttribute ULLA;
    ULLA.from_string(foo);
    UIntAttribute UIA;
    UIA.from_string(foo);
    LongLongAttribute LLA;
    LLA.from_string(foo);
    FloatAttribute FA;
    FA.from_string(foo);
    DoubleAttribute DA;
    DA.from_string(foo);
    IntAttribute IA;
    IA.from_string(foo);
    LongAttribute LA;
    LA.from_string(foo);
    return 0;
}
