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
#include <CepGen/Event/Event.h>
#include <CepGen/Modules/ProcessFactory.h>
#include <CepGen/Physics/PDG.h>
#include <CepGen/Process/Process.h>

#include "CepGenSuperChic/SuperChicInterface.h"

using namespace cepgen;

class SuperChicProcess final : public cepgen::proc::Process {
public:
  explicit SuperChicProcess(const ParametersList& params) : proc::Process(params) {
    superchic::process().proc = steer<int>("process");
    superchic::survin1().isurv = steer<int>("softSurvivalEffects");
    superchic::survin().sfaci = superchic::survin1().isurv > 0;
    superchic::fillCharArray(superchic::in().intag, steer<std::string>("intag"));
    superchic::fillCharArray(superchic::out_com().outtag, steer<std::string>("outtag"));
    superchic::supinit();
  }

  proc::ProcessPtr clone() const override { return proc::ProcessPtr(new SuperChicProcess(*this)); }

  static ParametersDescription description() {
    auto desc = proc::Process::description();
    desc.setDescription("SuperChic process");
    desc.add<int>("process", 59).setDescription("SuperChic process number to generate");
    desc.addAs<int>("softSurvivalEffects", 0)
        .allow(0, "none")
        .allow(1, "1+gamma")
        .allow(2, "1-gamma")
        .allow(3, "1+gamma(s)")
        .allow(4, "1-gamma(s)")
        .setDescription("soft survival effects modelling [sfaci/isurv]");
    desc.add<std::string>("intag", "input").setDescription("input files tag");
    desc.add<std::string>("outtag", "output").setDescription("output files tag");
    return desc;
  }

private:
  void addEventContent() override {
    proc::Process::setEventContent(
        {{Particle::IncomingBeam1, {PDG::proton}},
         {Particle::IncomingBeam2, {PDG::proton}},
         {Particle::OutgoingBeam1, {PDG::proton}},
         {Particle::OutgoingBeam2, {PDG::proton}},
         {Particle::Parton1, {superchic::gam_com().gamma ? (spdgid_t)PDG::photon : (spdgid_t)PDG::invalid}},
         {Particle::Parton2, {superchic::gam_com().gamma ? (spdgid_t)PDG::photon : (spdgid_t)PDG::invalid}},
         {Particle::CentralSystem, {superchic::pdg().pdgid.at(5), superchic::pdg().pdgid.at(6)}}});
    //TODO: postfix for secondary decays
  }

  double computeWeight() override {
    double wgt = 1.;
    const auto weight = superchic::cs(m_coords_, wgt);
    return weight;
  }

  void prepareKinematics() override {
    std::string beams_mode;
    switch (kinematics().incomingBeams().mode()) {
      case mode::Kinematics::ElasticElastic:
        beams_mode = "el";
        break;
      case mode::Kinematics::ElasticInelastic:
        beams_mode = "sda";
        superchic::bveg1().ndim += 1;
        break;
      case mode::Kinematics::InelasticElastic:
        beams_mode = "sdb";
        superchic::bveg1().ndim += 1;
        break;
      case mode::Kinematics::InelasticInelastic:
        beams_mode = "dd";
        superchic::bveg1().ndim += 2;
        break;
      default:
        throw CG_FATAL("SuperChicProcess:prepareKinematics") << "Invalid beams mode selected.";
    }
    superchic::fillCharArray(superchic::diff_com().diff, beams_mode);
    superchic::vars().s = kinematics().incomingBeams().s();
    superchic::vars().rts = kinematics().incomingBeams().sqrtS();
    superchic::setBeamsPdgIds(event()(Particle::IncomingBeam1)[0].integerPdgId(),
                              event()(Particle::IncomingBeam2)[0].integerPdgId());
    m_coords_.resize(superchic::bveg1().ndim);
    for (int i = 0; i < superchic::bveg1().ndim; ++i)
      defineVariable(m_coords_.at(i),
                     Mapping::linear,
                     //{superchic::bveg1().xl.at(i), superchic::bveg1().xu.at(i)},
                     {0., 1.},
                     "var_" + std::to_string(i));
    superchic::header();
  }

  void fillKinematics() override {}

  std::vector<double> m_coords_;
};

REGISTER_PROCESS("superchic", SuperChicProcess);
