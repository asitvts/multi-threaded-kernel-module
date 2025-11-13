KDIR ?= /lib/modules/$(shell uname -r)/build

obj-m += thread.o

all:
	make -C $(KDIR) M=$(PWD) modules

clean:
	make -C $(KDIR) M=$(PWD) clean

