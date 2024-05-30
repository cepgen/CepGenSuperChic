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
  struct bveg1_t {
    std::array<double, 10> xl, xu;
    double acc;
    int ndim, ncall, itmx, nprn;
  };
  struct diff_com_t {
    std::array<char, 3> diff, diffsd;
  };
  struct difftot_com_t {
    int difftot;
  };
  struct gam_com_t {
    int gamma;
  };
  struct hepevt_t {
    int nevhep, nhep;
    std::array<int, 4000> isthep, idhep, jmohep[2], jdahep[2];
    std::array<double, 4000> phep[5], vhep[4];
  };
  struct in_t {
    std::array<char, 100> intag;
  };
  struct ion_t {
    double az, dz, rz, an, dn, rn, dzg, rzg, dng, rng, rcore, nshell;
  };
  struct out_com_t {
    std::array<char, 100> outtag;
  };
  struct pdg_t {
    std::array<int, 20> pdgid;
  };
  struct process_t {
    int proc, dps, hel;
  };
  struct survin_t {
    int sfaci;
  };
  struct survin1_t {
    int isurv;
  };
  struct vars_t {
    double s, rts, yx, mx, rtsnn;
  };
}  // namespace superchic

namespace {
  extern double cs_(double rarr[10], double* wgt);
  extern void header_();
  extern void supinit_();
  extern superchic::btype_t btype_;
  extern superchic::bveg1_t bveg1_;
  extern superchic::diff_com_t diff_com_;
  extern superchic::difftot_com_t difftot_com_;
  extern superchic::gam_com_t gam_com_;
  extern superchic::hepevt_t hepevt_;
  extern superchic::in_t in_;
  extern superchic::ion_t ion_;
  extern superchic::out_com_t out_com_;
  extern superchic::pdg_t pdg_;
  extern superchic::process_t process_;
  extern superchic::survin_t survin_;
  extern superchic::survin1_t survin1_;
  extern superchic::vars_t vars_;
}  // namespace
}

namespace superchic {
  /// Calculate CEP cross section
  inline double cs(std::vector<double>& coords, double& wgt) { return cs_(coords.data(), &wgt); }
  inline void header() { header_(); }    ///< Print out header information
  inline void supinit() { supinit_(); }  ///< Initialise process dependent parameters

  inline btype_t& btype() { return btype_; }
  inline bveg1_t& bveg1() { return bveg1_; }
  inline diff_com_t& diff_com() { return diff_com_; }
  inline difftot_com_t& difftot_com() { return difftot_com_; }
  inline gam_com_t& gam_com() { return gam_com_; }
  inline hepevt_t& hepevt() { return hepevt_; }
  inline in_t& in() { return in_; }
  inline ion_t& ion() { return ion_; }
  inline out_com_t& out_com() { return out_com_; }
  inline pdg_t& pdg() { return pdg_; }
  inline process_t& process() { return process_; }
  inline survin_t& survin() { return survin_; }
  inline survin1_t& survin1() { return survin1_; }
  inline vars_t& vars() { return vars_; }

  void fillChars(char*, size_t, const std::string&);
  template <size_t N>
  inline void fillCharArray(std::array<char, N>& arr, const std::string& str) {
    fillChars(arr.data(), arr.size(), str);
  }
  void setBeamsPdgIds(int, int);
}  // namespace superchic

#endif
