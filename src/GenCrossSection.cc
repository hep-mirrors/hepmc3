// -*- C++ -*-
//
// This file is part of HepMC
// Copyright (C) 2014-2023 The HepMC collaboration (see AUTHORS for details)
//
/**
 *  @file GenCrossSection.cc
 *  @brief Implementation of \b class GenCrossSection
 *
 */
#include <cmath> // std::abs
#include <cstdlib> // atoi
#include <cstring> // memcmp
#include <iomanip>
#include <sstream>
#include <limits>

#include "HepMC3/GenCrossSection.h"
#include "HepMC3/GenEvent.h"


namespace HepMC3 {


int GenCrossSection::windx(const std::string& wName) const {
    if ( !event() || !event()->run_info() ) {return 0;}
    return event()->run_info()->weight_index(wName);
}

void GenCrossSection::set_cross_section(const double& xs, const double& xs_err, const long& n_acc, const long& n_att) {
    const double cross_section       = xs;
    const double cross_section_error = xs_err;
    accepted_events     = n_acc;
    attempted_events    = n_att;
    const size_t N = std::max( event() ? event()->weights().size() : 0, size_t{1});
    cross_sections = std::vector<double>(N, cross_section);
    cross_section_errors = std::vector<double>(N, cross_section_error);
}


void GenCrossSection::set_cross_section(const std::vector<double>& xs, const std::vector<double>& xs_err, const long& n_acc, const long& n_att) {
    cross_sections       = xs;
    cross_section_errors = xs_err;
    accepted_events     = n_acc;
    attempted_events    = n_att;
}


bool GenCrossSection::from_string(const std::string &att) {
	if (att.empty()) return false;
    const char *cursor = att.data();
    cross_sections.clear();
    cross_section_errors.clear();


    const double cross_section = atof(cursor);
    cross_sections.emplace_back(cross_section);

    if ( !(cursor = strchr(cursor+1, ' ')) ) {return false;}
    const double cross_section_error = atof(cursor);
    cross_section_errors.emplace_back(cross_section_error);

    if ( !(cursor = strchr(cursor+1, ' ')) ) {
        accepted_events = -1;
        attempted_events = -1;
        return false;
    } else {
        accepted_events = atoi(cursor);
        if ( !(cursor = strchr(cursor+1, ' ')) ) { attempted_events = -1; return false;}
        else { attempted_events = atoi(cursor); }
    }
    const size_t nweights = event() ? std::max(event()->weights().size(), size_t{1}) : size_t{1};
    for (;;) {
        if ( !(cursor = strchr(cursor+1, ' ')) ) break;
        cross_sections.emplace_back(atof(cursor));
        if ( !(cursor = strchr(cursor+1, ' ')) ) break;
        cross_section_errors.emplace_back(atof(cursor));
    }
    if (cross_sections.size() != cross_section_errors.size()) {
        HEPMC3_WARNING_LEVEL(800,"GenCrossSection::from_string: number of cross-sections and errors differ "
                             << cross_sections.size() << " vs  "  << cross_section_errors.size() << "). Ill-formed input:" << att)
    }
    // Use the default values to fill the vector to the size of N.
    const size_t oldxsecsize = cross_sections.size();
    if (oldxsecsize > 1 && oldxsecsize != nweights) {
        HEPMC3_WARNING_LEVEL(800,"GenCrossSection::from_string: the number of cross-sections (N = " << cross_sections.size() << ") does not match the number of weights (Nw = " << (event() ? static_cast<int>(event()->weights().size()) : -1) << ")")
    }
    for (size_t i = oldxsecsize; i < nweights; i++) {
        cross_sections.emplace_back(cross_section);
        cross_section_errors.emplace_back(cross_section_error);
    }
    return true;
}


bool GenCrossSection::to_string(std::string &att) const {
    std::ostringstream os;

    os << std::setprecision(8) << std::scientific
       << (cross_sections.empty()?0.0:cross_sections.at(0)) << " "
       << (cross_section_errors.empty()?0.0:cross_section_errors.at(0)) << " "
       << accepted_events << " "
       << attempted_events;
    if (event() && !event()->weights().empty() &&
            cross_sections.size() > 1 &&
            event()->weights().size() != cross_sections.size() ) {
        HEPMC3_WARNING_LEVEL(800,"GenCrossSection::to_string: the number of cross-sections (N = "<< cross_sections.size() << ") does not match the number of weights (Nw = "<< (event() ? static_cast<int>(event()->weights().size()) : -1) << ")")
    }
    for (size_t i = 1; i < cross_sections.size(); ++i ) {
        os << " " << cross_sections.at(i) << " " << (cross_section_errors.size()>i?cross_section_errors.at(i):0.0);
    }
    att = os.str();

    return true;
}

bool GenCrossSection::operator==(const GenCrossSection& a) const {
             if 
             (
             accepted_events != a.get_accepted_events() ||
             attempted_events != a.get_attempted_events() ||
             cross_sections.size() != a.xsecs().size() ||
             cross_section_errors.size() != a.xsec_errs().size()
             )  return false;
             for (size_t i = 0; i < cross_sections.size(); ++i )  if (std::abs(cross_sections[i]-a.xsecs()[i]) > std::numeric_limits<double>::epsilon() ) return false;
             for (size_t i = 0; i < cross_section_errors.size(); ++i )  if (std::abs(cross_section_errors[i]-a.xsec_errs()[i]) > std::numeric_limits<double>::epsilon() ) return false;
             return true;
}

bool GenCrossSection::operator!=(const GenCrossSection& a) const {
    return !( a == *this );
}

bool GenCrossSection::is_valid() const {
    if ( cross_sections.empty() ) { return false; }
    if ( cross_section_errors.empty() ) { return false; }
    if ( cross_section_errors.size() != cross_sections.size() ) { return false; }
    if ( cross_sections.at(0)       != 0 ) { return true; }
    if ( cross_section_errors.at(0) != 0 ) { return true; }
    return false;
}

} // namespace HepMC3
