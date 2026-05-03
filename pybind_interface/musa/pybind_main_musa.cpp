#include "pybind_main_musa.h"

#include "../../lib/fuser_mqubit.h"
#include "../../lib/gates_cirq.h"
#include "../../lib/io.h"
#include "../../lib/run_qsim.h"
#include "../../lib/simulator_cuda.h"

namespace qsim {
  using Simulator = SimulatorCUDA<float>;

  struct Factory {
    explicit Factory(const py::dict& options) {
      ss_params.num_threads = ParseOptions<unsigned>(options, "gsst\0");
      ss_params.num_dblocks = ParseOptions<unsigned>(options, "gdb\0");
    }

    using Simulator = qsim::Simulator;
    using StateSpace = Simulator::StateSpace;

    using Gate = Cirq::GateCirq<float>;
    using Runner = QSimRunner<IO, MultiQubitGateFuser<IO, Gate>, Factory>;
    using RunnerQT =
        QSimRunner<IO, MultiQubitGateFuser<IO, const Gate*>, Factory>;
    using RunnerParameter = Runner::Parameter;
    using NoisyRunner = qsim::QuantumTrajectorySimulator<IO, Gate, RunnerQT>;
    using NoisyRunnerParameter = NoisyRunner::Parameter;

    StateSpace CreateStateSpace() const {
      return StateSpace(ss_params);
    }

    Simulator CreateSimulator() const {
      return Simulator();
    }

    StateSpace::Parameter ss_params;
  };

  inline void SetFlushToZeroAndDenormalsAreZeros() {}
  inline void ClearFlushToZeroAndDenormalsAreZeros() {}
}

#include "../pybind_main.cpp"
