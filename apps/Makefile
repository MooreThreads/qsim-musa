CXX_TARGETS = $(shell find . -maxdepth 1 -name '*.cc')
CXX_TARGETS := $(CXX_TARGETS:%.cc=%.x)

CUDA_TARGETS = $(shell find . -maxdepth 1 -name '*cuda.cu')
CUDA_TARGETS := $(CUDA_TARGETS:%cuda.cu=%cuda.x)

CUSTATEVEC_TARGETS = $(shell find . -maxdepth 1 -name "*custatevec.cu")
CUSTATEVEC_TARGETS := $(CUSTATEVEC_TARGETS:%custatevec.cu=%custatevec.x)

CUSTATEVECEX_TARGETS = $(shell find . -maxdepth 1 -name "*custatevecex.cu")
CUSTATEVECEX_TARGETS := $(CUSTATEVECEX_TARGETS:%custatevecex.cu=%custatevecex.x)

HIP_TARGETS = $(shell find . -maxdepth 1 -name '*cuda.cu')
HIP_TARGETS := $(HIP_TARGETS:%cuda.cu=%hip.x)

MUSA_TARGETS = $(shell find . -maxdepth 1 -name '*cuda.cu')
MUSA_TARGETS := $(MUSA_TARGETS:%cuda.cu=%musa.x)

.PHONY: qsim
qsim: $(CXX_TARGETS)

.PHONY: qsim-cuda
qsim-cuda: $(CUDA_TARGETS)

.PHONY: qsim-custatevec
qsim-custatevec: $(CUSTATEVEC_TARGETS)

.PHONY: qsim-custatevecex
qsim-custatevecex: $(CUSTATEVECEX_TARGETS)

.PHONY: qsim-hip
qsim-hip: $(HIP_TARGETS)

.PHONY: qsim-musa
qsim-musa: $(MUSA_TARGETS)

%.x: %.cc
	$(CXX) -o ./$@ $< $(CXXFLAGS) $(ARCHFLAGS)

%cuda.x: %cuda.cu
	$(NVCC) -o ./$@ $< $(NVCCFLAGS)

%custatevec.x: %custatevec.cu
	$(NVCC) -o ./$@ $< $(NVCCFLAGS) $(CUSTATEVECFLAGS)

%custatevecex.x: %custatevecex.cu
	$(NVCC) -o ./$@ $< $(NVCCFLAGS) $(CUSTATEVECFLAGS)

%hip.x: %cuda.cu
	$(HIPCC) -o ./$@ $< $(HIPCCFLAGS)

%musa.x: %cuda.cu
	$(MCC) -mtgpu -o ./$@ $< $(MCCFLAGS) -I$(MUSA_HOME)/include -L$(MUSA_HOME)/lib -lmusart -lmusa

.PHONY: clean
clean:
	-rm -f ./*.x ./*.a ./*.so ./*.mod
