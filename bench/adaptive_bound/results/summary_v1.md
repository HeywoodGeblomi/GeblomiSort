## Gate cells (k-run, scored)

| n | k | median calls | median B | median calls/B | 95% CI | L (literal) | median digit reads | in-model | M (qualified) | routes (of 30) | pdq calls/B | std calls/B |
|--:|--:|--:|--:|--:|:--:|:--:|--:|:--:|:--:|:--|--:|--:|
| 2^10 | 1 | 1278 | 1024 | 1.248 | [1.248, 1.248] | PASS | 0 | yes | PASS | reverse:12, sorted:18 | 2.01 | 10.64 |
| 2^10 | 2 | 15802 | 1844 | 8.634 | [8.277, 9.575] | FAIL | 0 | yes | FAIL | patterned:30 | 7.00 | 9.80 |
| 2^10 | 3 | 15570 | 2286 | 6.901 | [6.579, 7.265] | FAIL | 0 | yes | FAIL | patterned:30 | 5.62 | 6.36 |
| 2^10 | 4 | 15614 | 2590 | 5.934 | [5.773, 6.290] | FAIL | 0 | yes | FAIL | patterned:30 | 4.94 | 5.41 |
| 2^10 | 8 | 15672 | 3722 | 4.204 | [4.175, 4.405] | FAIL | 0 | yes | FAIL | patterned:30 | 3.46 | 3.59 |
| 2^10 | 16 | 14951 | 4584 | 3.306 | [1.466, 3.401] | FAIL | 0 | yes | FAIL | patterned:17, random:13 | 2.71 | 2.86 |
| 2^10 | 64 | 6818 | 6628 | 1.031 | [1.023, 1.035] | PASS | 2048 | NO (radix) | FAIL | random:30 | 1.81 | 1.88 |
| 2^14 | 1 | 16638 | 16384 | 1.016 | [1.016, 1.016] | PASS | 0 | yes | PASS | reverse:11, sorted:19 | 2.00 | 16.63 |
| 2^14 | 2 | 22696 | 29368 | 0.772 | [0.579, 1.120] | PASS | 65533 | NO (radix) | FAIL | patterned:8, random:22 | 9.39 | 13.53 |
| 2^14 | 3 | 15560 | 37188 | 0.435 | [0.358, 0.520] | PASS | 65534 | NO (radix) | FAIL | patterned:7, random:23 | 7.78 | 10.22 |
| 2^14 | 4 | 14797 | 43380 | 0.339 | [0.304, 3.543] | FAIL | 65530 | NO (radix) | FAIL | patterned:10, random:20 | 6.68 | 8.23 |
| 2^14 | 8 | 12898 | 58205 | 0.217 | [0.212, 0.247] | PASS | 65534 | NO (radix) | FAIL | patterned:6, random:24 | 4.90 | 5.44 |
| 2^14 | 16 | 11510 | 73227 | 0.154 | [0.152, 0.170] | PASS | 65534 | NO (radix) | FAIL | patterned:6, random:24 | 3.90 | 4.23 |
| 2^14 | 64 | 10784 | 104987 | 0.103 | [0.102, 0.104] | PASS | 65535 | NO (radix) | FAIL | random:30 | 2.68 | 2.83 |
| 2^18 | 1 | 262398 | 262144 | 1.001 | [1.001, 1.001] | PASS | 0 | yes | PASS | reverse:15, sorted:15 | 2.50 | 19.38 |
| 2^18 | 2 | 1280736 | 496608 | 2.667 | [2.515, 12.136] | FAIL | 1048542 | NO (radix) | FAIL | patterned:13, random:17 | 11.85 | 19.79 |
| 2^18 | 3 | 1276084 | 597486 | 2.517 | [2.068, 9.415] | FAIL | 1048542 | NO (radix) | FAIL | patterned:13, random:17 | 10.12 | 15.07 |
| 2^18 | 4 | 1263232 | 694220 | 1.878 | [1.775, 5.219] | FAIL | 1048542 | NO (radix) | FAIL | patterned:10, random:20 | 8.55 | 10.87 |
| 2^18 | 8 | 1243630 | 947424 | 1.339 | [1.311, 6.274] | FAIL | 1048537 | NO (radix) | FAIL | patterned:12, random:18 | 6.24 | 7.67 |
| 2^18 | 16 | 1233482 | 1163352 | 1.080 | [1.052, 5.053] | FAIL | 1048544 | NO (radix) | FAIL | patterned:12, random:18 | 5.07 | 5.72 |
| 2^18 | 64 | 5892722 | 1677239 | 3.523 | [0.740, 3.592] | FAIL | 0 | yes | FAIL | patterned:17, random:13 | 3.48 | 3.74 |
| 2^22 | 1 | 4194558 | 4194304 | 1.000 | [1.000, 1.000] | PASS | 0 | yes | PASS | reverse:17, sorted:13 | 3.00 | 20.13 |
| 2^22 | 2 | 5300469 | 8019585 | 0.656 | [0.497, 14.784] | FAIL | 25165232 | NO (radix) | FAIL | patterned:11, random:19 | 14.53 | 25.57 |
| 2^22 | 3 | 4243308 | 9089836 | 0.455 | [0.377, 11.674] | FAIL | 25164446 | NO (radix) | FAIL | patterned:12, random:18 | 12.72 | 20.51 |
| 2^22 | 4 | 4987954 | 10834587 | 0.481 | [0.337, 9.825] | FAIL | 25164834 | NO (radix) | FAIL | patterned:13, random:17 | 10.67 | 13.76 |
| 2^22 | 8 | 3363414 | 14919918 | 0.226 | [0.207, 7.647] | FAIL | 25165482 | NO (radix) | FAIL | patterned:12, random:18 | 7.80 | 9.33 |
| 2^22 | 16 | 3033170 | 18690567 | 0.162 | [0.152, 3.196] | FAIL | 25165652 | NO (radix) | FAIL | patterned:10, random:20 | 6.14 | 7.04 |
| 2^22 | 64 | 2704133 | 26945457 | 0.100 | [0.099, 4.189] | FAIL | 25165674 | NO (radix) | FAIL | patterned:12, random:18 | 4.25 | 4.77 |

L (literal, as approved): 10/28 cells pass -> claim DOES NOT HOLD
M (comparison-model qualified): 4/28 cells pass -> claim DOES NOT HOLD
- k=1: L pass 4/4, M pass 4/4
- k=2: L pass 1/4, M pass 0/4
- k=3: L pass 1/4, M pass 0/4
- k=4: L pass 0/4, M pass 0/4
- k=8: L pass 1/4, M pass 0/4
- k=16: L pass 1/4, M pass 0/4
- k=64: L pass 2/4, M pass 0/4

## Controls (reported only, not scored; ratio uses declared B of the control's own run structure)

| kind | n | median calls | median B | median calls/B | median digit reads | routes | pdq calls/B | std calls/B |
|:--|--:|--:|--:|--:|--:|:--|--:|--:|
| random | 2^10 | 6812 | 1024 | 6.652 | 2047 | random:30 | 11.45 | 11.94 |
| sorted | 2^10 | 1278 | 1024 | 1.248 | 0 | sorted:30 | 2.01 | 10.64 |
| reverse | 2^10 | 1278 | 1024 | 1.248 | 0 | reverse:30 | 3.03 | 8.13 |
| organpipe | 2^10 | 17460 | 2043 | 8.548 | 0 | patterned:30 | 6.90 | 9.76 |
| random | 2^14 | 10745 | 16384 | 0.656 | 65535 | random:30 | 15.76 | 16.91 |
| sorted | 2^14 | 16638 | 16384 | 1.016 | 0 | sorted:30 | 2.00 | 16.63 |
| reverse | 2^14 | 16638 | 16384 | 1.016 | 0 | reverse:30 | 3.00 | 12.13 |
| organpipe | 2^14 | 18718 | 32761 | 0.571 | 65534 | random:30 | 9.92 | 16.73 |
| random | 2^18 | 1219112 | 262144 | 4.651 | 1048547 | random:30 | 20.17 | 21.73 |
| sorted | 2^18 | 262398 | 262144 | 1.001 | 0 | sorted:30 | 2.00 | 22.63 |
| reverse | 2^18 | 262398 | 262144 | 1.001 | 0 | reverse:30 | 3.00 | 16.13 |
| organpipe | 2^18 | 7307366 | 524279 | 13.938 | 0 | patterned:30 | 13.10 | 23.61 |
| random | 2^22 | 2592296 | 4194304 | 0.618 | 25165696 | random:30 | 24.54 | 26.58 |
| sorted | 2^22 | 4194558 | 4194304 | 1.000 | 0 | sorted:30 | 2.00 | 28.63 |
| reverse | 2^22 | 4194558 | 4194304 | 1.000 | 0 | reverse:30 | 3.00 | 20.13 |
| organpipe | 2^22 | 144364562 | 8388597 | 17.210 | 0 | patterned:30 | 16.39 | 30.08 |

## Secondary: ratio using B from maximal monotone runs of the generated data (not scored)

| n | k | median maximal runs | median calls/B_maxrun |
|--:|--:|--:|--:|
| 2^10 | 1 | 1 | 1.248 |
| 2^10 | 2 | 2 | 8.641 |
| 2^10 | 3 | 3 | 6.898 |
| 2^10 | 4 | 4 | 5.932 |
| 2^10 | 8 | 8 | 4.201 |
| 2^10 | 16 | 16 | 3.303 |
| 2^10 | 64 | 64 | 1.030 |
| 2^14 | 1 | 1 | 1.016 |
| 2^14 | 2 | 2 | 0.772 |
| 2^14 | 3 | 3 | 0.435 |
| 2^14 | 4 | 4 | 0.339 |
| 2^14 | 8 | 8 | 0.217 |
| 2^14 | 16 | 16 | 0.154 |
| 2^14 | 64 | 64 | 0.103 |
| 2^18 | 1 | 1 | 1.001 |
| 2^18 | 2 | 2 | 2.667 |
| 2^18 | 3 | 3 | 2.517 |
| 2^18 | 4 | 4 | 1.878 |
| 2^18 | 8 | 8 | 1.339 |
| 2^18 | 16 | 16 | 1.079 |
| 2^18 | 64 | 64 | 3.523 |
| 2^22 | 1 | 1 | 1.000 |
| 2^22 | 2 | 2 | 0.656 |
| 2^22 | 3 | 3 | 0.455 |
| 2^22 | 4 | 4 | 0.481 |
| 2^22 | 8 | 8 | 0.226 |
| 2^22 | 16 | 16 | 0.162 |
| 2^22 | 64 | 64 | 0.100 |
