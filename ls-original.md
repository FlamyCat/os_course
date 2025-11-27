# Вывод системной утилиты ls

Команда:
```shell
ls -al /dev
```

```text
итого 0
drwxr-xr-x. 21 root      root          5320 ноя 27 21:05 ./
dr-xr-xr-x.  1 root      root           262 авг 31 13:54 ../
crw-------.  1 root      root     10,   260 ноя 26 12:06 acpi_thermal_rel
crw-r--r--.  1 root      root     10,   235 ноя 26 12:06 autofs
drwxr-xr-x.  2 root      root           860 ноя 27 16:13 block/
crw-rw----.  1 root      disk     10,   234 ноя 26 12:06 btrfs-control
drwxr-xr-x.  3 root      root            60 ноя 26 15:06 bus/
drwxr-xr-x.  2 root      root          5380 ноя 27 21:05 char/
crw--w----.  1 root      tty       5,     1 ноя 26 12:06 console
lrwxrwxrwx.  1 root      root            11 ноя 26 15:06 core -> /proc/kcore
drwxr-xr-x. 14 root      root           280 ноя 27 21:05 cpu/
crw-------.  1 root      root     10,   259 ноя 26 12:06 cpu_dma_latency
crw-------.  1 root      root     10,   203 ноя 26 12:06 cuse
drwxr-xr-x. 11 root      root           220 ноя 26 12:06 disk/
drwxr-xr-x.  2 root      root            60 ноя 26 15:06 dma_heap/
drwxr-xr-x.  3 root      root           140 ноя 26 12:06 dri/
crw-------.  1 root      root    238,     0 ноя 26 12:06 drm_dp_aux0
crw-------.  1 root      root    238,     1 ноя 26 12:06 drm_dp_aux1
crw-------.  1 root      root    238,     2 ноя 26 12:06 drm_dp_aux2
lrwxrwxrwx.  1 root      root            13 ноя 26 15:06 fd -> /proc/self/fd/
crw-rw-rw-.  1 root      root      1,     7 ноя 26 12:06 full
crw-rw-rw-.  1 root      root     10,   229 ноя 26 12:06 fuse
crw-------.  1 root      root    254,     0 ноя 26 12:06 gpiochip0
crw-------.  1 root      root    241,     0 ноя 26 12:06 hidraw0
crw-------.  1 root      root    241,     1 ноя 26 12:06 hidraw1
crw-------.  1 root      root    241,     2 ноя 27 21:05 hidraw2
crw-------.  1 root      root    241,     3 ноя 27 21:05 hidraw3
crw-------.  1 root      root     10,   228 ноя 26 12:06 hpet
drwxr-xr-x.  3 root      root             0 ноя 26 12:06 hugepages/
crw-------.  1 root      root     10,   183 ноя 26 12:06 hwrng
crw-------.  1 root      root     89,     0 ноя 26 12:06 i2c-0
crw-------.  1 root      root     89,     1 ноя 26 12:06 i2c-1
crw-rw----+  1 root      root     89,     2 ноя 26 12:06 i2c-2
crw-rw----+  1 root      root     89,     3 ноя 26 12:06 i2c-3
crw-rw----+  1 root      root     89,     4 ноя 26 12:06 i2c-4
crw-rw----+  1 root      root     89,     5 ноя 26 12:06 i2c-5
crw-rw----+  1 root      root     89,     6 ноя 26 12:06 i2c-6
crw-------.  1 root      root     89,     7 ноя 26 12:06 i2c-7
crw-------.  1 root      root     89,     8 ноя 26 12:06 i2c-8
crw-------.  1 root      root     89,     9 ноя 26 12:06 i2c-9
lrwxrwxrwx.  1 root      root            12 ноя 26 12:06 initctl -> /run/initctl|
drwxr-xr-x.  4 root      root           600 ноя 27 21:05 input/
crw-r--r--.  1 root      root      1,    11 ноя 26 12:06 kmsg
crw-rw-rw-.  1 root      kvm      10,   232 ноя 26 12:06 kvm
lrwxrwxrwx.  1 root      root            28 ноя 26 15:06 log -> /run/systemd/journal/dev-log=
brw-rw----.  1 root      disk      7,     0 ноя 26 12:06 loop0
brw-rw----.  1 root      disk      7,     1 ноя 26 12:06 loop1
brw-rw----.  1 root      disk      7,    10 ноя 26 12:06 loop10
brw-rw----.  1 root      disk      7,    11 ноя 26 12:06 loop11
brw-rw----.  1 root      disk      7,    12 ноя 26 12:06 loop12
brw-rw----.  1 root      disk      7,    13 ноя 26 12:06 loop13
brw-rw----.  1 root      disk      7,    14 ноя 26 12:06 loop14
brw-rw----.  1 root      disk      7,    15 ноя 26 12:06 loop15
brw-rw----.  1 root      disk      7,    16 ноя 26 12:06 loop16
brw-rw----.  1 root      disk      7,    17 ноя 26 12:06 loop17
brw-rw----.  1 root      disk      7,    18 ноя 26 12:06 loop18
brw-rw----.  1 root      disk      7,    19 ноя 26 12:06 loop19
brw-rw----.  1 root      disk      7,     2 ноя 26 12:06 loop2
brw-rw----.  1 root      disk      7,    20 ноя 26 12:06 loop20
brw-rw----.  1 root      disk      7,    21 ноя 26 12:06 loop21
brw-rw----.  1 root      disk      7,    22 ноя 26 12:06 loop22
brw-rw----.  1 root      disk      7,    23 ноя 26 12:06 loop23
brw-rw----.  1 root      disk      7,    24 ноя 26 12:06 loop24
brw-rw----.  1 root      disk      7,    25 ноя 26 12:06 loop25
brw-rw----.  1 root      disk      7,    26 ноя 26 12:06 loop26
brw-rw----.  1 root      disk      7,    27 ноя 26 12:06 loop27
brw-rw----.  1 root      disk      7,    28 ноя 26 12:06 loop28
brw-rw----.  1 root      disk      7,    29 ноя 26 12:06 loop29
brw-rw----.  1 root      disk      7,     3 ноя 26 12:06 loop3
brw-rw----.  1 root      disk      7,    30 ноя 27 16:13 loop30
brw-rw----.  1 root      disk      7,     4 ноя 26 12:06 loop4
brw-rw----.  1 root      disk      7,     5 ноя 26 12:06 loop5
brw-rw----.  1 root      disk      7,     6 ноя 26 12:06 loop6
brw-rw----.  1 root      disk      7,     7 ноя 26 12:06 loop7
brw-rw----.  1 root      disk      7,     8 ноя 26 12:06 loop8
brw-rw----.  1 root      disk      7,     9 ноя 26 12:06 loop9
crw-rw----.  1 root      disk     10,   237 ноя 26 12:06 loop-control
crw-rw----.  1 root      lp        6,     0 ноя 26 12:06 lp0
crw-rw----.  1 root      lp        6,     1 ноя 26 12:06 lp1
crw-rw----.  1 root      lp        6,     2 ноя 26 12:06 lp2
crw-rw----.  1 root      lp        6,     3 ноя 26 12:06 lp3
drwxr-xr-x.  2 root      root            60 ноя 26 15:06 mapper/
crw-------.  1 root      root     10,   227 ноя 26 12:06 mcelog
crw-rw----+  1 root      video   234,     0 ноя 26 12:06 media0
crw-------.  1 root      root    235,     0 ноя 26 12:06 mei0
crw-r-----.  1 root      kmem      1,     1 ноя 26 12:06 mem
drwxrwxrwt.  2 root      root            40 ноя 26 15:06 mqueue/
drwxr-xr-x.  3 root      root            60 ноя 26 12:06 mtd/
crw-------.  1 root      root     90,     0 ноя 26 12:06 mtd0
crw-------.  1 root      root     90,     1 ноя 26 12:06 mtd0ro
drwxr-xr-x.  2 root      root            60 ноя 26 12:06 net/
crw-------.  1 root      root    236,     0 ноя 26 12:06 ng0n1
crw-------.  1 root      root    236,     1 ноя 26 12:06 ng1n1
crw-rw-rw-.  1 root      root      1,     3 ноя 26 12:06 null
crw-------.  1 root      root    237,     0 ноя 27 21:05 nvme0
brw-rw----.  1 root      disk    259,     0 ноя 26 12:06 nvme0n1
brw-rw----.  1 root      disk    259,     1 ноя 26 12:06 nvme0n1p1
brw-rw----.  1 root      disk    259,     2 ноя 26 12:06 nvme0n1p2
brw-rw----.  1 root      disk    259,     3 ноя 26 12:06 nvme0n1p3
crw-------.  1 root      root    237,     1 ноя 27 21:05 nvme1
brw-rw----.  1 root      disk    259,     4 ноя 26 12:06 nvme1n1
brw-rw----.  1 root      disk    259,     5 ноя 26 12:06 nvme1n1p1
brw-rw----.  1 root      disk    259,     6 ноя 26 12:06 nvme1n1p2
brw-rw----.  1 root      disk    259,     7 ноя 26 12:06 nvme1n1p3
brw-rw----.  1 root      disk    259,     8 ноя 26 12:06 nvme1n1p4
crw-------.  1 root      root     10,   144 ноя 26 12:06 nvram
crw-r-----.  1 root      kmem      1,     4 ноя 26 12:06 port
crw-------.  1 root      root    108,     0 ноя 26 12:06 ppp
crw-rw-rw-.  1 root      tty       5,     2 ноя 27 21:25 ptmx
crw-------.  1 root      root    246,     0 ноя 26 12:06 ptp0
drwxr-xr-x.  2 root      root             0 ноя 26 15:06 pts/
crw-rw-rw-.  1 root      root      1,     8 ноя 26 12:06 random
crw-rw-r--+  1 root      root     10,   242 ноя 26 12:06 rfkill
lrwxrwxrwx.  1 root      root             4 ноя 26 12:06 rtc -> rtc0
crw-------.  1 root      root    249,     0 ноя 26 12:06 rtc0
drwxrwxrwt.  2 root      root           100 ноя 27 21:29 shm/
crw-------.  1 root      root     10,   231 ноя 26 12:06 snapshot
drwxr-xr-x.  3 root      root           380 ноя 26 12:06 snd/
lrwxrwxrwx.  1 root      root            15 ноя 26 15:06 stderr -> /proc/self/fd/2
lrwxrwxrwx.  1 root      root            15 ноя 26 15:06 stdin -> /proc/self/fd/0
lrwxrwxrwx.  1 root      root            15 ноя 26 15:06 stdout -> /proc/self/fd/1
crw-rw----.  1 tss       root     10,   224 ноя 26 12:06 tpm0
crw-rw----.  1 root      tss     252, 65536 ноя 26 12:06 tpmrm0
crw-rw-rw-.  1 root      tty       5,     0 ноя 27 17:39 tty
crw--w----.  1 root      tty       4,     0 ноя 27 18:01 tty0
crw--w----.  1 root      tty       4,     1 ноя 27 18:01 tty1
crw--w----.  1 root      tty       4,    10 ноя 26 12:06 tty10
crw--w----.  1 root      tty       4,    11 ноя 26 12:06 tty11
crw--w----.  1 root      tty       4,    12 ноя 26 12:06 tty12
crw--w----.  1 root      tty       4,    13 ноя 26 12:06 tty13
crw--w----.  1 root      tty       4,    14 ноя 26 12:06 tty14
crw--w----.  1 root      tty       4,    15 ноя 26 12:06 tty15
crw--w----.  1 root      tty       4,    16 ноя 26 12:06 tty16
crw--w----.  1 root      tty       4,    17 ноя 26 12:06 tty17
crw--w----.  1 root      tty       4,    18 ноя 26 12:06 tty18
crw--w----.  1 root      tty       4,    19 ноя 26 12:06 tty19
crw--w----.  1 Aleksandr tty       4,     2 ноя 26 12:06 tty2
crw--w----.  1 root      tty       4,    20 ноя 26 12:06 tty20
crw--w----.  1 root      tty       4,    21 ноя 26 12:06 tty21
crw--w----.  1 root      tty       4,    22 ноя 26 12:06 tty22
crw--w----.  1 root      tty       4,    23 ноя 26 12:06 tty23
crw--w----.  1 root      tty       4,    24 ноя 26 12:06 tty24
crw--w----.  1 root      tty       4,    25 ноя 26 12:06 tty25
crw--w----.  1 root      tty       4,    26 ноя 26 12:06 tty26
crw--w----.  1 root      tty       4,    27 ноя 26 12:06 tty27
crw--w----.  1 root      tty       4,    28 ноя 26 12:06 tty28
crw--w----.  1 root      tty       4,    29 ноя 26 12:06 tty29
crw--w----.  1 root      tty       4,     3 ноя 26 12:06 tty3
crw--w----.  1 root      tty       4,    30 ноя 26 12:06 tty30
crw--w----.  1 root      tty       4,    31 ноя 26 12:06 tty31
crw--w----.  1 root      tty       4,    32 ноя 26 12:06 tty32
crw--w----.  1 root      tty       4,    33 ноя 26 12:06 tty33
crw--w----.  1 root      tty       4,    34 ноя 26 12:06 tty34
crw--w----.  1 root      tty       4,    35 ноя 26 12:06 tty35
crw--w----.  1 root      tty       4,    36 ноя 26 12:06 tty36
crw--w----.  1 root      tty       4,    37 ноя 26 12:06 tty37
crw--w----.  1 root      tty       4,    38 ноя 26 12:06 tty38
crw--w----.  1 root      tty       4,    39 ноя 26 12:06 tty39
crw--w----.  1 root      tty       4,     4 ноя 26 12:06 tty4
crw--w----.  1 root      tty       4,    40 ноя 26 12:06 tty40
crw--w----.  1 root      tty       4,    41 ноя 26 12:06 tty41
crw--w----.  1 root      tty       4,    42 ноя 26 12:06 tty42
crw--w----.  1 root      tty       4,    43 ноя 26 12:06 tty43
crw--w----.  1 root      tty       4,    44 ноя 26 12:06 tty44
crw--w----.  1 root      tty       4,    45 ноя 26 12:06 tty45
crw--w----.  1 root      tty       4,    46 ноя 26 12:06 tty46
crw--w----.  1 root      tty       4,    47 ноя 26 12:06 tty47
crw--w----.  1 root      tty       4,    48 ноя 26 12:06 tty48
crw--w----.  1 root      tty       4,    49 ноя 26 12:06 tty49
crw--w----.  1 root      tty       4,     5 ноя 26 12:06 tty5
crw--w----.  1 root      tty       4,    50 ноя 26 12:06 tty50
crw--w----.  1 root      tty       4,    51 ноя 26 12:06 tty51
crw--w----.  1 root      tty       4,    52 ноя 26 12:06 tty52
crw--w----.  1 root      tty       4,    53 ноя 26 12:06 tty53
crw--w----.  1 root      tty       4,    54 ноя 26 12:06 tty54
crw--w----.  1 root      tty       4,    55 ноя 26 12:06 tty55
crw--w----.  1 root      tty       4,    56 ноя 26 12:06 tty56
crw--w----.  1 root      tty       4,    57 ноя 26 12:06 tty57
crw--w----.  1 root      tty       4,    58 ноя 26 12:06 tty58
crw--w----.  1 root      tty       4,    59 ноя 26 12:06 tty59
crw--w----.  1 root      tty       4,     6 ноя 26 12:06 tty6
crw--w----.  1 root      tty       4,    60 ноя 26 12:06 tty60
crw--w----.  1 root      tty       4,    61 ноя 26 12:06 tty61
crw--w----.  1 root      tty       4,    62 ноя 26 12:06 tty62
crw--w----.  1 root      tty       4,    63 ноя 26 12:06 tty63
crw--w----.  1 root      tty       4,     7 ноя 26 12:06 tty7
crw--w----.  1 root      tty       4,     8 ноя 26 12:06 tty8
crw--w----.  1 root      tty       4,     9 ноя 26 12:06 tty9
crw-rw----.  1 root      dialout   4,    64 ноя 26 12:06 ttyS0
crw-rw----.  1 root      dialout   4,    65 ноя 26 12:06 ttyS1
crw-rw----.  1 root      dialout   4,    74 ноя 26 12:06 ttyS10
crw-rw----.  1 root      dialout   4,    75 ноя 26 12:06 ttyS11
crw-rw----.  1 root      dialout   4,    76 ноя 26 12:06 ttyS12
crw-rw----.  1 root      dialout   4,    77 ноя 26 12:06 ttyS13
crw-rw----.  1 root      dialout   4,    78 ноя 26 12:06 ttyS14
crw-rw----.  1 root      dialout   4,    79 ноя 26 12:06 ttyS15
crw-rw----.  1 root      dialout   4,    80 ноя 26 12:06 ttyS16
crw-rw----.  1 root      dialout   4,    81 ноя 26 12:06 ttyS17
crw-rw----.  1 root      dialout   4,    82 ноя 26 12:06 ttyS18
crw-rw----.  1 root      dialout   4,    83 ноя 26 12:06 ttyS19
crw-rw----.  1 root      dialout   4,    66 ноя 26 12:06 ttyS2
crw-rw----.  1 root      dialout   4,    84 ноя 26 12:06 ttyS20
crw-rw----.  1 root      dialout   4,    85 ноя 26 12:06 ttyS21
crw-rw----.  1 root      dialout   4,    86 ноя 26 12:06 ttyS22
crw-rw----.  1 root      dialout   4,    87 ноя 26 12:06 ttyS23
crw-rw----.  1 root      dialout   4,    88 ноя 26 12:06 ttyS24
crw-rw----.  1 root      dialout   4,    89 ноя 26 12:06 ttyS25
crw-rw----.  1 root      dialout   4,    90 ноя 26 12:06 ttyS26
crw-rw----.  1 root      dialout   4,    91 ноя 26 12:06 ttyS27
crw-rw----.  1 root      dialout   4,    92 ноя 26 12:06 ttyS28
crw-rw----.  1 root      dialout   4,    93 ноя 26 12:06 ttyS29
crw-rw----.  1 root      dialout   4,    67 ноя 26 12:06 ttyS3
crw-rw----.  1 root      dialout   4,    94 ноя 26 12:06 ttyS30
crw-rw----.  1 root      dialout   4,    95 ноя 26 12:06 ttyS31
crw-rw----.  1 root      dialout   4,    68 ноя 26 12:06 ttyS4
crw-rw----.  1 root      dialout   4,    69 ноя 26 12:06 ttyS5
crw-rw----.  1 root      dialout   4,    70 ноя 26 12:06 ttyS6
crw-rw----.  1 root      dialout   4,    71 ноя 26 12:06 ttyS7
crw-rw----.  1 root      dialout   4,    72 ноя 26 12:06 ttyS8
crw-rw----.  1 root      dialout   4,    73 ноя 26 12:06 ttyS9
crw-rw----+  1 root      kvm      10,   258 ноя 26 12:06 udmabuf
crw-------.  1 root      root     10,   239 ноя 26 15:06 uhid
crw-------.  1 root      root     10,   223 ноя 26 12:06 uinput
crw-rw-rw-.  1 root      root      1,     9 ноя 26 12:06 urandom
drwxr-xr-x.  2 root      root            80 ноя 27 21:05 usb/
crw-------.  1 root      root    243,     0 ноя 26 12:06 usbmon0
crw-------.  1 root      root    243,     1 ноя 26 12:06 usbmon1
crw-------.  1 root      root    243,     2 ноя 26 12:06 usbmon2
crw-------.  1 root      root     10,   257 ноя 26 12:06 userfaultfd
drwxr-xr-x.  4 root      root            80 ноя 26 12:06 v4l/
crw-rw----.  1 root      tty       7,     0 ноя 26 12:06 vcs
crw-rw----.  1 root      tty       7,     1 ноя 26 12:06 vcs1
crw-rw----.  1 root      tty       7,    12 ноя 27 18:01 vcs12
crw-rw----.  1 root      tty       7,     2 ноя 26 12:06 vcs2
crw-rw----.  1 root      tty       7,     3 ноя 26 12:06 vcs3
crw-rw----.  1 root      tty       7,     4 ноя 26 12:06 vcs4
crw-rw----.  1 root      tty       7,     5 ноя 26 12:06 vcs5
crw-rw----.  1 root      tty       7,     6 ноя 26 12:06 vcs6
crw-rw----.  1 root      tty       7,   128 ноя 26 12:06 vcsa
crw-rw----.  1 root      tty       7,   129 ноя 26 12:06 vcsa1
crw-rw----.  1 root      tty       7,   140 ноя 27 18:01 vcsa12
crw-rw----.  1 root      tty       7,   130 ноя 26 12:06 vcsa2
crw-rw----.  1 root      tty       7,   131 ноя 26 12:06 vcsa3
crw-rw----.  1 root      tty       7,   132 ноя 26 12:06 vcsa4
crw-rw----.  1 root      tty       7,   133 ноя 26 12:06 vcsa5
crw-rw----.  1 root      tty       7,   134 ноя 26 12:06 vcsa6
crw-rw----.  1 root      tty       7,    64 ноя 26 12:06 vcsu
crw-rw----.  1 root      tty       7,    65 ноя 26 12:06 vcsu1
crw-rw----.  1 root      tty       7,    76 ноя 27 18:01 vcsu12
crw-rw----.  1 root      tty       7,    66 ноя 26 12:06 vcsu2
crw-rw----.  1 root      tty       7,    67 ноя 26 12:06 vcsu3
crw-rw----.  1 root      tty       7,    68 ноя 26 12:06 vcsu4
crw-rw----.  1 root      tty       7,    69 ноя 26 12:06 vcsu5
crw-rw----.  1 root      tty       7,    70 ноя 26 12:06 vcsu6
drwxr-xr-x.  2 root      root            60 ноя 26 12:06 vfio/
crw-------.  1 root      root     10,   256 ноя 26 12:06 vga_arbiter
crw-------.  1 root      root     10,   137 ноя 26 12:06 vhci
crw-rw-rw-.  1 root      kvm      10,   238 ноя 26 12:06 vhost-net
crw-rw-rw-.  1 root      kvm      10,   241 ноя 26 12:06 vhost-vsock
crw-rw----+  1 root      video    81,     0 ноя 26 12:06 video0
crw-rw----+  1 root      video    81,     1 ноя 26 12:06 video1
crw-------.  1 root      root     10,   130 ноя 26 12:06 watchdog
crw-------.  1 root      root    245,     0 ноя 26 12:06 watchdog0
crw-------.  1 root      root    245,     1 ноя 26 12:06 watchdog1
crw-rw-rw-.  1 root      root      1,     5 ноя 26 12:06 zero
brw-rw----.  1 root      disk    251,     0 ноя 26 12:06 zram0
```