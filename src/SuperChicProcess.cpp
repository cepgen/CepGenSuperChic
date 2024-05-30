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
  }

  proc::ProcessPtr clone() const override { return proc::ProcessPtr(new SuperChicProcess(*this)); }

  void addEventContent() override {
    proc::Process::setEventContent({{Particle::IncomingBeam1, {PDG::proton}},
                                    {Particle::IncomingBeam2, {PDG::proton}},
                                    {Particle::Parton1, {PDG::photon}},
                                    {Particle::Parton2, {PDG::photon}},
                                    {Particle::OutgoingBeam1, {PDG::proton}},
                                    {Particle::OutgoingBeam2, {PDG::proton}},
                                    {Particle::CentralSystem, {}}});
  }

  double computeWeight() override {}

  void prepareKinematics() override {
    superchic::setBeamsPdgIds(event()(Particle::IncomingBeam1)[0].integerPdgId(),
                              event()(Particle::IncomingBeam2)[0].integerPdgId());
    superchic::supinit();
    //defineVariable(m_u_t1_, Mapping::linear, {0., 1.}, "u_t1");
    superchic::header();
  }

  void fillKinematics() override {}

  static ParametersDescription description() {
    auto desc = proc::Process::description();
    desc.setDescription("SuperChic process");
    desc.add<int>("process", 59).setDescription("SuperChic process number to generate");
    return desc;
  }

private:
};

REGISTER_PROCESS("superchic", SuperChicProcess);
