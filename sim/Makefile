
TOP = multi_standard_rx
# 加入 --trace 生成波形追踪文件
VERILATOR_FLAGS = -Wall --cc --exe --build --trace

all: sim

sim:
	verilator $(VERILATOR_FLAGS) --Wno-WIDTHTRUNC --Wno-UNUSEDSIGNAL --Wno-CASEINCOMPLETE \
	../rtl/$(TOP).v ../rtl/mode_ctrl.v ../rtl/sync_detect.v ../rtl/demapper.v tb_$(TOP).cpp


run:
	./obj_dir/V$(TOP)

clean:
	rm -rf obj_dir *.log