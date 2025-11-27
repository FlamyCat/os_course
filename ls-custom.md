# Вывод собственной реализации ls

Команды:

```shell
cmake --build ./cmake-build-debug
chmod +x cmake-build-debug/os_course
./cmake-build-debug/os_course -al /dev
```

```text
total 0
drwxr-xr-x 21 root      root          5320 Nov 27 21:05 ./
dr-xr-xr-x  1 root      root           262 Aug 31 13:54 ../
crw-------  1 root      root     10,   260 Nov 26 12:06 acpi_thermal_rel
crw-r--r--  1 root      root     10,   235 Nov 26 12:06 autofs
drwxr-xr-x  2 root      root           860 Nov 27 16:13 block/
crw-rw----  1 root      disk     10,   234 Nov 26 12:06 btrfs-control
drwxr-xr-x  3 root      root            60 Nov 26 15:06 bus/
drwxr-xr-x  2 root      root          5380 Nov 27 21:05 char/
crw--w----  1 root      tty       5,     1 Nov 26 12:06 console
lrwxrwxrwx  1 root      root            11 Nov 26 15:06 core -> /proc/kcore
drwxr-xr-x 14 root      root           280 Nov 27 21:05 cpu/
crw-------  1 root      root     10,   259 Nov 26 12:06 cpu_dma_latency
crw-------  1 root      root     10,   203 Nov 26 12:06 cuse
drwxr-xr-x 11 root      root           220 Nov 26 12:06 disk/
drwxr-xr-x  2 root      root            60 Nov 26 15:06 dma_heap/
drwxr-xr-x  3 root      root           140 Nov 26 12:06 dri/
crw-------  1 root      root    238,     0 Nov 26 12:06 drm_dp_aux0
crw-------  1 root      root    238,     1 Nov 26 12:06 drm_dp_aux1
crw-------  1 root      root    238,     2 Nov 26 12:06 drm_dp_aux2
lrwxrwxrwx  1 root      root            13 Nov 26 15:06 fd -> /proc/self/fd/
crw-rw-rw-  1 root      root      1,     7 Nov 26 12:06 full
crw-rw-rw-  1 root      root     10,   229 Nov 26 12:06 fuse
crw-------  1 root      root    254,     0 Nov 26 12:06 gpiochip0
crw-------  1 root      root    241,     0 Nov 26 12:06 hidraw0
crw-------  1 root      root    241,     1 Nov 26 12:06 hidraw1
crw-------  1 root      root    241,     2 Nov 27 21:05 hidraw2
crw-------  1 root      root    241,     3 Nov 27 21:05 hidraw3
crw-------  1 root      root     10,   228 Nov 26 12:06 hpet
drwxr-xr-x  3 root      root             0 Nov 26 12:06 hugepages/
crw-------  1 root      root     10,   183 Nov 26 12:06 hwrng
crw-------  1 root      root     89,     0 Nov 26 12:06 i2c-0
crw-------  1 root      root     89,     1 Nov 26 12:06 i2c-1
crw-rw----  1 root      root     89,     2 Nov 26 12:06 i2c-2
crw-rw----  1 root      root     89,     3 Nov 26 12:06 i2c-3
crw-rw----  1 root      root     89,     4 Nov 26 12:06 i2c-4
crw-rw----  1 root      root     89,     5 Nov 26 12:06 i2c-5
crw-rw----  1 root      root     89,     6 Nov 26 12:06 i2c-6
crw-------  1 root      root     89,     7 Nov 26 12:06 i2c-7
crw-------  1 root      root     89,     8 Nov 26 12:06 i2c-8
crw-------  1 root      root     89,     9 Nov 26 12:06 i2c-9
lrwxrwxrwx  1 root      root            12 Nov 26 12:06 initctl -> /run/initctl|
drwxr-xr-x  4 root      root           600 Nov 27 21:05 input/
crw-r--r--  1 root      root      1,    11 Nov 26 12:06 kmsg
crw-rw-rw-  1 root      kvm      10,   232 Nov 26 12:06 kvm
lrwxrwxrwx  1 root      root            28 Nov 26 15:06 log -> /run/systemd/journal/dev-log=
crw-rw----  1 root      disk     10,   237 Nov 26 12:06 loop-control
brw-rw----  1 root      disk      7,     0 Nov 26 12:06 loop0
brw-rw----  1 root      disk      7,     1 Nov 26 12:06 loop1
brw-rw----  1 root      disk      7,    10 Nov 26 12:06 loop10
brw-rw----  1 root      disk      7,    11 Nov 26 12:06 loop11
brw-rw----  1 root      disk      7,    12 Nov 26 12:06 loop12
brw-rw----  1 root      disk      7,    13 Nov 26 12:06 loop13
brw-rw----  1 root      disk      7,    14 Nov 26 12:06 loop14
brw-rw----  1 root      disk      7,    15 Nov 26 12:06 loop15
brw-rw----  1 root      disk      7,    16 Nov 26 12:06 loop16
brw-rw----  1 root      disk      7,    17 Nov 26 12:06 loop17
brw-rw----  1 root      disk      7,    18 Nov 26 12:06 loop18
brw-rw----  1 root      disk      7,    19 Nov 26 12:06 loop19
brw-rw----  1 root      disk      7,     2 Nov 26 12:06 loop2
brw-rw----  1 root      disk      7,    20 Nov 26 12:06 loop20
brw-rw----  1 root      disk      7,    21 Nov 26 12:06 loop21
brw-rw----  1 root      disk      7,    22 Nov 26 12:06 loop22
brw-rw----  1 root      disk      7,    23 Nov 26 12:06 loop23
brw-rw----  1 root      disk      7,    24 Nov 26 12:06 loop24
brw-rw----  1 root      disk      7,    25 Nov 26 12:06 loop25
brw-rw----  1 root      disk      7,    26 Nov 26 12:06 loop26
brw-rw----  1 root      disk      7,    27 Nov 26 12:06 loop27
brw-rw----  1 root      disk      7,    28 Nov 26 12:06 loop28
brw-rw----  1 root      disk      7,    29 Nov 26 12:06 loop29
brw-rw----  1 root      disk      7,     3 Nov 26 12:06 loop3
brw-rw----  1 root      disk      7,    30 Nov 27 16:13 loop30
brw-rw----  1 root      disk      7,     4 Nov 26 12:06 loop4
brw-rw----  1 root      disk      7,     5 Nov 26 12:06 loop5
brw-rw----  1 root      disk      7,     6 Nov 26 12:06 loop6
brw-rw----  1 root      disk      7,     7 Nov 26 12:06 loop7
brw-rw----  1 root      disk      7,     8 Nov 26 12:06 loop8
brw-rw----  1 root      disk      7,     9 Nov 26 12:06 loop9
crw-rw----  1 root      lp        6,     0 Nov 26 12:06 lp0
crw-rw----  1 root      lp        6,     1 Nov 26 12:06 lp1
crw-rw----  1 root      lp        6,     2 Nov 26 12:06 lp2
crw-rw----  1 root      lp        6,     3 Nov 26 12:06 lp3
drwxr-xr-x  2 root      root            60 Nov 26 15:06 mapper/
crw-------  1 root      root     10,   227 Nov 26 12:06 mcelog
crw-rw----  1 root      video   234,     0 Nov 26 12:06 media0
crw-------  1 root      root    235,     0 Nov 26 12:06 mei0
crw-r-----  1 root      kmem      1,     1 Nov 26 12:06 mem
drwxrwxrwt  2 root      root            40 Nov 26 15:06 mqueue/
drwxr-xr-x  3 root      root            60 Nov 26 12:06 mtd/
crw-------  1 root      root     90,     0 Nov 26 12:06 mtd0
crw-------  1 root      root     90,     1 Nov 26 12:06 mtd0ro
drwxr-xr-x  2 root      root            60 Nov 26 12:06 net/
crw-------  1 root      root    236,     0 Nov 26 12:06 ng0n1
crw-------  1 root      root    236,     1 Nov 26 12:06 ng1n1
crw-rw-rw-  1 root      root      1,     3 Nov 26 12:06 null
crw-------  1 root      root    237,     0 Nov 27 21:05 nvme0
brw-rw----  1 root      disk    259,     0 Nov 26 12:06 nvme0n1
brw-rw----  1 root      disk    259,     1 Nov 26 12:06 nvme0n1p1
brw-rw----  1 root      disk    259,     2 Nov 26 12:06 nvme0n1p2
brw-rw----  1 root      disk    259,     3 Nov 26 12:06 nvme0n1p3
crw-------  1 root      root    237,     1 Nov 27 21:05 nvme1
brw-rw----  1 root      disk    259,     4 Nov 26 12:06 nvme1n1
brw-rw----  1 root      disk    259,     5 Nov 26 12:06 nvme1n1p1
brw-rw----  1 root      disk    259,     6 Nov 26 12:06 nvme1n1p2
brw-rw----  1 root      disk    259,     7 Nov 26 12:06 nvme1n1p3
brw-rw----  1 root      disk    259,     8 Nov 26 12:06 nvme1n1p4
crw-------  1 root      root     10,   144 Nov 26 12:06 nvram
crw-r-----  1 root      kmem      1,     4 Nov 26 12:06 port
crw-------  1 root      root    108,     0 Nov 26 12:06 ppp
crw-rw-rw-  1 root      tty       5,     2 Nov 27 21:25 ptmx
crw-------  1 root      root    246,     0 Nov 26 12:06 ptp0
drwxr-xr-x  2 root      root             0 Nov 26 15:06 pts/
crw-rw-rw-  1 root      root      1,     8 Nov 26 12:06 random
crw-rw-r--  1 root      root     10,   242 Nov 26 12:06 rfkill
lrwxrwxrwx  1 root      root             4 Nov 26 12:06 rtc -> rtc0
crw-------  1 root      root    249,     0 Nov 26 12:06 rtc0
drwxrwxrwt  2 root      root           100 Nov 27 21:25 shm/
crw-------  1 root      root     10,   231 Nov 26 12:06 snapshot
drwxr-xr-x  3 root      root           380 Nov 26 12:06 snd/
lrwxrwxrwx  1 root      root            15 Nov 26 15:06 stderr -> /proc/self/fd/2
lrwxrwxrwx  1 root      root            15 Nov 26 15:06 stdin -> /proc/self/fd/0
lrwxrwxrwx  1 root      root            15 Nov 26 15:06 stdout -> /proc/self/fd/1
crw-rw----  1 tss       root     10,   224 Nov 26 12:06 tpm0
crw-rw----  1 root      tss     252, 65536 Nov 26 12:06 tpmrm0
crw-rw-rw-  1 root      tty       5,     0 Nov 27 17:39 tty
crw--w----  1 root      tty       4,     0 Nov 27 18:01 tty0
crw--w----  1 root      tty       4,     1 Nov 27 18:01 tty1
crw--w----  1 root      tty       4,    10 Nov 26 12:06 tty10
crw--w----  1 root      tty       4,    11 Nov 26 12:06 tty11
crw--w----  1 root      tty       4,    12 Nov 26 12:06 tty12
crw--w----  1 root      tty       4,    13 Nov 26 12:06 tty13
crw--w----  1 root      tty       4,    14 Nov 26 12:06 tty14
crw--w----  1 root      tty       4,    15 Nov 26 12:06 tty15
crw--w----  1 root      tty       4,    16 Nov 26 12:06 tty16
crw--w----  1 root      tty       4,    17 Nov 26 12:06 tty17
crw--w----  1 root      tty       4,    18 Nov 26 12:06 tty18
crw--w----  1 root      tty       4,    19 Nov 26 12:06 tty19
crw--w----  1 Aleksandr tty       4,     2 Nov 26 12:06 tty2
crw--w----  1 root      tty       4,    20 Nov 26 12:06 tty20
crw--w----  1 root      tty       4,    21 Nov 26 12:06 tty21
crw--w----  1 root      tty       4,    22 Nov 26 12:06 tty22
crw--w----  1 root      tty       4,    23 Nov 26 12:06 tty23
crw--w----  1 root      tty       4,    24 Nov 26 12:06 tty24
crw--w----  1 root      tty       4,    25 Nov 26 12:06 tty25
crw--w----  1 root      tty       4,    26 Nov 26 12:06 tty26
crw--w----  1 root      tty       4,    27 Nov 26 12:06 tty27
crw--w----  1 root      tty       4,    28 Nov 26 12:06 tty28
crw--w----  1 root      tty       4,    29 Nov 26 12:06 tty29
crw--w----  1 root      tty       4,     3 Nov 26 12:06 tty3
crw--w----  1 root      tty       4,    30 Nov 26 12:06 tty30
crw--w----  1 root      tty       4,    31 Nov 26 12:06 tty31
crw--w----  1 root      tty       4,    32 Nov 26 12:06 tty32
crw--w----  1 root      tty       4,    33 Nov 26 12:06 tty33
crw--w----  1 root      tty       4,    34 Nov 26 12:06 tty34
crw--w----  1 root      tty       4,    35 Nov 26 12:06 tty35
crw--w----  1 root      tty       4,    36 Nov 26 12:06 tty36
crw--w----  1 root      tty       4,    37 Nov 26 12:06 tty37
crw--w----  1 root      tty       4,    38 Nov 26 12:06 tty38
crw--w----  1 root      tty       4,    39 Nov 26 12:06 tty39
crw--w----  1 root      tty       4,     4 Nov 26 12:06 tty4
crw--w----  1 root      tty       4,    40 Nov 26 12:06 tty40
crw--w----  1 root      tty       4,    41 Nov 26 12:06 tty41
crw--w----  1 root      tty       4,    42 Nov 26 12:06 tty42
crw--w----  1 root      tty       4,    43 Nov 26 12:06 tty43
crw--w----  1 root      tty       4,    44 Nov 26 12:06 tty44
crw--w----  1 root      tty       4,    45 Nov 26 12:06 tty45
crw--w----  1 root      tty       4,    46 Nov 26 12:06 tty46
crw--w----  1 root      tty       4,    47 Nov 26 12:06 tty47
crw--w----  1 root      tty       4,    48 Nov 26 12:06 tty48
crw--w----  1 root      tty       4,    49 Nov 26 12:06 tty49
crw--w----  1 root      tty       4,     5 Nov 26 12:06 tty5
crw--w----  1 root      tty       4,    50 Nov 26 12:06 tty50
crw--w----  1 root      tty       4,    51 Nov 26 12:06 tty51
crw--w----  1 root      tty       4,    52 Nov 26 12:06 tty52
crw--w----  1 root      tty       4,    53 Nov 26 12:06 tty53
crw--w----  1 root      tty       4,    54 Nov 26 12:06 tty54
crw--w----  1 root      tty       4,    55 Nov 26 12:06 tty55
crw--w----  1 root      tty       4,    56 Nov 26 12:06 tty56
crw--w----  1 root      tty       4,    57 Nov 26 12:06 tty57
crw--w----  1 root      tty       4,    58 Nov 26 12:06 tty58
crw--w----  1 root      tty       4,    59 Nov 26 12:06 tty59
crw--w----  1 root      tty       4,     6 Nov 26 12:06 tty6
crw--w----  1 root      tty       4,    60 Nov 26 12:06 tty60
crw--w----  1 root      tty       4,    61 Nov 26 12:06 tty61
crw--w----  1 root      tty       4,    62 Nov 26 12:06 tty62
crw--w----  1 root      tty       4,    63 Nov 26 12:06 tty63
crw--w----  1 root      tty       4,     7 Nov 26 12:06 tty7
crw--w----  1 root      tty       4,     8 Nov 26 12:06 tty8
crw--w----  1 root      tty       4,     9 Nov 26 12:06 tty9
crw-rw----  1 root      dialout   4,    64 Nov 26 12:06 ttyS0
crw-rw----  1 root      dialout   4,    65 Nov 26 12:06 ttyS1
crw-rw----  1 root      dialout   4,    74 Nov 26 12:06 ttyS10
crw-rw----  1 root      dialout   4,    75 Nov 26 12:06 ttyS11
crw-rw----  1 root      dialout   4,    76 Nov 26 12:06 ttyS12
crw-rw----  1 root      dialout   4,    77 Nov 26 12:06 ttyS13
crw-rw----  1 root      dialout   4,    78 Nov 26 12:06 ttyS14
crw-rw----  1 root      dialout   4,    79 Nov 26 12:06 ttyS15
crw-rw----  1 root      dialout   4,    80 Nov 26 12:06 ttyS16
crw-rw----  1 root      dialout   4,    81 Nov 26 12:06 ttyS17
crw-rw----  1 root      dialout   4,    82 Nov 26 12:06 ttyS18
crw-rw----  1 root      dialout   4,    83 Nov 26 12:06 ttyS19
crw-rw----  1 root      dialout   4,    66 Nov 26 12:06 ttyS2
crw-rw----  1 root      dialout   4,    84 Nov 26 12:06 ttyS20
crw-rw----  1 root      dialout   4,    85 Nov 26 12:06 ttyS21
crw-rw----  1 root      dialout   4,    86 Nov 26 12:06 ttyS22
crw-rw----  1 root      dialout   4,    87 Nov 26 12:06 ttyS23
crw-rw----  1 root      dialout   4,    88 Nov 26 12:06 ttyS24
crw-rw----  1 root      dialout   4,    89 Nov 26 12:06 ttyS25
crw-rw----  1 root      dialout   4,    90 Nov 26 12:06 ttyS26
crw-rw----  1 root      dialout   4,    91 Nov 26 12:06 ttyS27
crw-rw----  1 root      dialout   4,    92 Nov 26 12:06 ttyS28
crw-rw----  1 root      dialout   4,    93 Nov 26 12:06 ttyS29
crw-rw----  1 root      dialout   4,    67 Nov 26 12:06 ttyS3
crw-rw----  1 root      dialout   4,    94 Nov 26 12:06 ttyS30
crw-rw----  1 root      dialout   4,    95 Nov 26 12:06 ttyS31
crw-rw----  1 root      dialout   4,    68 Nov 26 12:06 ttyS4
crw-rw----  1 root      dialout   4,    69 Nov 26 12:06 ttyS5
crw-rw----  1 root      dialout   4,    70 Nov 26 12:06 ttyS6
crw-rw----  1 root      dialout   4,    71 Nov 26 12:06 ttyS7
crw-rw----  1 root      dialout   4,    72 Nov 26 12:06 ttyS8
crw-rw----  1 root      dialout   4,    73 Nov 26 12:06 ttyS9
crw-rw----  1 root      kvm      10,   258 Nov 26 12:06 udmabuf
crw-------  1 root      root     10,   239 Nov 26 15:06 uhid
crw-------  1 root      root     10,   223 Nov 26 12:06 uinput
crw-rw-rw-  1 root      root      1,     9 Nov 26 12:06 urandom
drwxr-xr-x  2 root      root            80 Nov 27 21:05 usb/
crw-------  1 root      root    243,     0 Nov 26 12:06 usbmon0
crw-------  1 root      root    243,     1 Nov 26 12:06 usbmon1
crw-------  1 root      root    243,     2 Nov 26 12:06 usbmon2
crw-------  1 root      root     10,   257 Nov 26 12:06 userfaultfd
drwxr-xr-x  4 root      root            80 Nov 26 12:06 v4l/
crw-rw----  1 root      tty       7,     0 Nov 26 12:06 vcs
crw-rw----  1 root      tty       7,     1 Nov 26 12:06 vcs1
crw-rw----  1 root      tty       7,    12 Nov 27 18:01 vcs12
crw-rw----  1 root      tty       7,     2 Nov 26 12:06 vcs2
crw-rw----  1 root      tty       7,     3 Nov 26 12:06 vcs3
crw-rw----  1 root      tty       7,     4 Nov 26 12:06 vcs4
crw-rw----  1 root      tty       7,     5 Nov 26 12:06 vcs5
crw-rw----  1 root      tty       7,     6 Nov 26 12:06 vcs6
crw-rw----  1 root      tty       7,   128 Nov 26 12:06 vcsa
crw-rw----  1 root      tty       7,   129 Nov 26 12:06 vcsa1
crw-rw----  1 root      tty       7,   140 Nov 27 18:01 vcsa12
crw-rw----  1 root      tty       7,   130 Nov 26 12:06 vcsa2
crw-rw----  1 root      tty       7,   131 Nov 26 12:06 vcsa3
crw-rw----  1 root      tty       7,   132 Nov 26 12:06 vcsa4
crw-rw----  1 root      tty       7,   133 Nov 26 12:06 vcsa5
crw-rw----  1 root      tty       7,   134 Nov 26 12:06 vcsa6
crw-rw----  1 root      tty       7,    64 Nov 26 12:06 vcsu
crw-rw----  1 root      tty       7,    65 Nov 26 12:06 vcsu1
crw-rw----  1 root      tty       7,    76 Nov 27 18:01 vcsu12
crw-rw----  1 root      tty       7,    66 Nov 26 12:06 vcsu2
crw-rw----  1 root      tty       7,    67 Nov 26 12:06 vcsu3
crw-rw----  1 root      tty       7,    68 Nov 26 12:06 vcsu4
crw-rw----  1 root      tty       7,    69 Nov 26 12:06 vcsu5
crw-rw----  1 root      tty       7,    70 Nov 26 12:06 vcsu6
drwxr-xr-x  2 root      root            60 Nov 26 12:06 vfio/
crw-------  1 root      root     10,   256 Nov 26 12:06 vga_arbiter
crw-------  1 root      root     10,   137 Nov 26 12:06 vhci
crw-rw-rw-  1 root      kvm      10,   238 Nov 26 12:06 vhost-net
crw-rw-rw-  1 root      kvm      10,   241 Nov 26 12:06 vhost-vsock
crw-rw----  1 root      video    81,     0 Nov 26 12:06 video0
crw-rw----  1 root      video    81,     1 Nov 26 12:06 video1
crw-------  1 root      root     10,   130 Nov 26 12:06 watchdog
crw-------  1 root      root    245,     0 Nov 26 12:06 watchdog0
crw-------  1 root      root    245,     1 Nov 26 12:06 watchdog1
crw-rw-rw-  1 root      root      1,     5 Nov 26 12:06 zero
brw-rw----  1 root      disk    251,     0 Nov 26 12:06 zram0
```