/*
 *  CepGen: a central exclusive processes event generator
 *  Copyright (C) 2024  Laurent Forthomme
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, either version 3 of the License, or
 *  any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef CepGenSuperChic_SuperChicInterface_h
#define CepGenSuperChic_SuperChicInterface_h

#include <array>

extern "C" {

namespace superchic {
  struct btype_t {
    std::array<char, 10> beam;
  };
  struct ion_t {
    double az, dz, rz, an, dn, rn, dzg, rzg, dng, rng, rcore, nshell;
  };
  struct process_t {
    int proc, dps, hel;
  };
}  // namespace superchic

namespace {
  extern void header_();
  extern void supinit_();
  extern superchic::btype_t btype_;
  extern superchic::ion_t ion_;
  extern superchic::process_t process_;
}  // namespace
}

namespace superchic {
  inline void header() { header_(); }    ///< Print out header information
  inline void supinit() { supinit_(); }  ///< Initialise process dependent parameters
  inline btype_t& btype() { return btype_; }
  inline ion_t& ion() { return ion_; }
  inline process_t& process() { return process_; }
  void setBeamsPdgIds(int, int);
}  // namespace superchic

#endif
