// -*- C++ -*-
//
// This file is part of HepMC
// Copyright (C) 2014-2026 The HepMC collaboration (see AUTHORS for details)
//
// -- Purpose: Verifies that search functions do not fail on null pointer.
//

#include "HepMC3/GenEvent.h"
#include "HepMC3/GenParticle.h"
#include "HepMC3/GenVertex.h"
#include "HepMC3/Relatives.h"
int main() {
    std::shared_ptr<HepMC3::GenParticle> p =  nullptr;
    std::shared_ptr<HepMC3::GenVertex> v =  nullptr;
    auto p_ANCESTORS = HepMC3::Relatives::ANCESTORS(p);
    if(!p_ANCESTORS.empty()) return 1;
    auto p_DESCENDANTS = HepMC3::Relatives::DESCENDANTS(p);
    if(!p_DESCENDANTS.empty()) return 1;
    auto p_CHILDREN = HepMC3::Relatives::CHILDREN(p);
    if(!p_CHILDREN.empty()) return 1;
    auto p_PARENTS = HepMC3::Relatives::PARENTS(p);
    if(!p_PARENTS.empty()) return 1;
    auto v_ANCESTORS = HepMC3::Relatives::ANCESTORS(v);
    if(!v_ANCESTORS.empty()) return 1;
    auto v_DESCENDANTS = HepMC3::Relatives::DESCENDANTS(v);
    if(!v_DESCENDANTS.empty()) return 1;
    auto v_CHILDREN = HepMC3::Relatives::CHILDREN(v);
    if(!v_CHILDREN.empty()) return 1;
    auto v_PARENTS = HepMC3::Relatives::PARENTS(v);
    if(!v_PARENTS.empty()) return 1;
    return 0;
}
