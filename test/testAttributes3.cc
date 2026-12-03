// -*- C++ -*-
//
// This file is part of HepMC
// Copyright (C) 2014-2026 The HepMC collaboration (see AUTHORS for details)
//
// -- Purpose: Verifies == operator for some standard attributes.
// 
#include "HepMC3/GenEvent.h"
#include "HepMC3/GenPdfInfo.h"
#include "HepMC3/GenCrossSection.h"
using namespace HepMC3;
int main()
{
	const std::string fooC("10.0 1.0 100  2000");
    const std::string fooP("42 17 1.23456789e-03 9.87654321e+02 -3.45678901e-05 7.89123456e+01 2.34567890e-08 0 1");

    auto e1 = std::make_shared<GenEvent>();
    auto e2 = std::make_shared<GenEvent>();

    auto C1 = std::make_shared<GenCrossSection>();
    C1->from_string(fooC);
    e1->set_cross_section(C1);

    auto C2 = std::make_shared<GenCrossSection>();
    C2->from_string(fooC);
    e2->set_cross_section(C2);

    if (*(e1->cross_section().get()) != *(e2->cross_section().get())) return 1;

    auto P1 = std::make_shared<GenPdfInfo>();
    P1->from_string(fooP);
    e1->set_pdf_info(P1);

    auto P2 = std::make_shared<GenPdfInfo>();
    P2->from_string(fooP);
    e2->set_pdf_info(P2);
 
    if (*(e1->pdf_info().get()) != *(e2->pdf_info().get())) return 2;

    return 0;
}
