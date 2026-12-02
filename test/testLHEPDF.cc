// This file is part of HepMC
// Copyright (C) 2014-2026 The HepMC collaboration (see AUTHORS for details)
//
// -- Purpose: Verifies the I/O for LHE PDF tag.
//
#include "HepMC3/LHEF.h"
#include <limits>
#include <cmath>
int main()
{
	LHEF::XMLTag a;
	a.contents = "100.0 200.0";
    LHEF::PDFInfo b = LHEF::PDFInfo(a);
    std::cout << b.xf1 << " " << b.xf2 << std::endl;
    if (std::abs(b.xf1 - 100.0) > std::numeric_limits<double>::epsilon()) return 1;
    if (std::abs(b.xf2 - 200.0) > std::numeric_limits<double>::epsilon()) return 1;
    return 0;
}
