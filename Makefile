# KDIR - Path to the compiled Linux kernel source tree (e.g., from Lab 3)
# !!! REPLACE WITH YOUR ACTUAL PATH !!!
KDIR := /home/kali/repos/linux-stable 

obj-m := hello.o

# III. Modify Makefile similar to appendix1: adding debug flags
# -g: Includes debugging information (required for addr2line)
# -O0: Disables optimization (helps match code lines exactly)
CFLAGS_MODULE += -g -O0

all:
	# ARCH and CROSS_COMPILE must be set in the environment
	make -C $(KDIR) M=$(PWD) modules

clean:
	make -C $(KDIR) M=$(PWD) clean
