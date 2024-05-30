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

#include <CepGen/Core/Exception.h>
#include <CepGen/Physics/HeavyIon.h>
#include <CepGen/Physics/PDG.h>

#include <cstring>

#include "CepGenSuperChic/SuperChicInterface.h"

using namespace std::string_literals;

namespace superchic {
  void setBeamsPdgIds(int pdgid1, int pdgid2) {
    std::string beam;
    if (cepgen::HeavyIon::isHI(pdgid1)) {
      const auto hi1 = cepgen::HeavyIon::fromPdgId(pdgid1);
      superchic::ion().az = (int)hi1.Z;
      superchic::ion().an = hi1.A;
      if (pdgid2 == cepgen::PDG::proton)
        beam = "ionp"s;
      else if (pdgid2 == pdgid1)
        beam = "ion"s;
      else
        throw CG_FATAL("superchic:setBeamsPdgIds") << "Asymmetric ion beams are not allowed in SuperChic.";
    } else {
      if (pdgid2 != pdgid1)
        throw CG_FATAL("superchic:setBeamsPdgIds")
            << "Only symmetric beams (or p/A) are allowed in SuperChic. Provided: " << pdgid1 << "/" << pdgid2 << ".";
      if (std::abs(pdgid1) == cepgen::PDG::proton)
        beam = "prot"s;
      else if (std::abs(pdgid1) == cepgen::PDG::electron)
        beam = "el"s;
    }
    if (beam.empty())
      throw CG_FATAL("superchic:setBeamsPdgIds")
          << "Failed to assign a SuperChic particle name to PDG ids=" << pdgid1 << "/" << pdgid2 << ".";
    CG_DEBUG("superchic:setBeamsPdgIds") << "Particle with PDG id=" << pdgid1 << "/" << pdgid2
                                         << " is assigned to beam mode name '" << beam << "'.";
    fillCharArray(superchic::btype().beam, beam);
  }

  void fillChars(char* arr, size_t size, const std::string& str) {
    std::fill_n(arr, size, 0);
    ::strcpy(arr, str.c_str());
    if (str.size() < size)
      arr[str.size()] = 0;
  }
}  // namespace superchic
