; Generated part: one jump per winmm export (see winmm.def), straight to the real DLL in System32.
; Then the event stubs: they save every volatile register, call our handler and jump on to the original, so they are
; right for any argument list and invisible to the caller.

EXTERN le2_winmm_real:QWORD
EXTERN le2_on_event_a:PROC
EXTERN le2_original_event_a:QWORD
EXTERN le2_on_event_b:PROC
EXTERN le2_original_event_b:QWORD
EXTERN le2_on_kill:PROC
EXTERN le2_original_kill:QWORD

.code

le2_winmm_stub_0 PROC
    jmp QWORD PTR [le2_winmm_real + 0]
le2_winmm_stub_0 ENDP
le2_winmm_stub_1 PROC
    jmp QWORD PTR [le2_winmm_real + 8]
le2_winmm_stub_1 ENDP
le2_winmm_stub_2 PROC
    jmp QWORD PTR [le2_winmm_real + 16]
le2_winmm_stub_2 ENDP
le2_winmm_stub_3 PROC
    jmp QWORD PTR [le2_winmm_real + 24]
le2_winmm_stub_3 ENDP
le2_winmm_stub_4 PROC
    jmp QWORD PTR [le2_winmm_real + 32]
le2_winmm_stub_4 ENDP
le2_winmm_stub_5 PROC
    jmp QWORD PTR [le2_winmm_real + 40]
le2_winmm_stub_5 ENDP
le2_winmm_stub_6 PROC
    jmp QWORD PTR [le2_winmm_real + 48]
le2_winmm_stub_6 ENDP
le2_winmm_stub_7 PROC
    jmp QWORD PTR [le2_winmm_real + 56]
le2_winmm_stub_7 ENDP
le2_winmm_stub_8 PROC
    jmp QWORD PTR [le2_winmm_real + 64]
le2_winmm_stub_8 ENDP
le2_winmm_stub_9 PROC
    jmp QWORD PTR [le2_winmm_real + 72]
le2_winmm_stub_9 ENDP
le2_winmm_stub_10 PROC
    jmp QWORD PTR [le2_winmm_real + 80]
le2_winmm_stub_10 ENDP
le2_winmm_stub_11 PROC
    jmp QWORD PTR [le2_winmm_real + 88]
le2_winmm_stub_11 ENDP
le2_winmm_stub_12 PROC
    jmp QWORD PTR [le2_winmm_real + 96]
le2_winmm_stub_12 ENDP
le2_winmm_stub_13 PROC
    jmp QWORD PTR [le2_winmm_real + 104]
le2_winmm_stub_13 ENDP
le2_winmm_stub_14 PROC
    jmp QWORD PTR [le2_winmm_real + 112]
le2_winmm_stub_14 ENDP
le2_winmm_stub_15 PROC
    jmp QWORD PTR [le2_winmm_real + 120]
le2_winmm_stub_15 ENDP
le2_winmm_stub_16 PROC
    jmp QWORD PTR [le2_winmm_real + 128]
le2_winmm_stub_16 ENDP
le2_winmm_stub_17 PROC
    jmp QWORD PTR [le2_winmm_real + 136]
le2_winmm_stub_17 ENDP
le2_winmm_stub_18 PROC
    jmp QWORD PTR [le2_winmm_real + 144]
le2_winmm_stub_18 ENDP
le2_winmm_stub_19 PROC
    jmp QWORD PTR [le2_winmm_real + 152]
le2_winmm_stub_19 ENDP
le2_winmm_stub_20 PROC
    jmp QWORD PTR [le2_winmm_real + 160]
le2_winmm_stub_20 ENDP
le2_winmm_stub_21 PROC
    jmp QWORD PTR [le2_winmm_real + 168]
le2_winmm_stub_21 ENDP
le2_winmm_stub_22 PROC
    jmp QWORD PTR [le2_winmm_real + 176]
le2_winmm_stub_22 ENDP
le2_winmm_stub_23 PROC
    jmp QWORD PTR [le2_winmm_real + 184]
le2_winmm_stub_23 ENDP
le2_winmm_stub_24 PROC
    jmp QWORD PTR [le2_winmm_real + 192]
le2_winmm_stub_24 ENDP
le2_winmm_stub_25 PROC
    jmp QWORD PTR [le2_winmm_real + 200]
le2_winmm_stub_25 ENDP
le2_winmm_stub_26 PROC
    jmp QWORD PTR [le2_winmm_real + 208]
le2_winmm_stub_26 ENDP
le2_winmm_stub_27 PROC
    jmp QWORD PTR [le2_winmm_real + 216]
le2_winmm_stub_27 ENDP
le2_winmm_stub_28 PROC
    jmp QWORD PTR [le2_winmm_real + 224]
le2_winmm_stub_28 ENDP
le2_winmm_stub_29 PROC
    jmp QWORD PTR [le2_winmm_real + 232]
le2_winmm_stub_29 ENDP
le2_winmm_stub_30 PROC
    jmp QWORD PTR [le2_winmm_real + 240]
le2_winmm_stub_30 ENDP
le2_winmm_stub_31 PROC
    jmp QWORD PTR [le2_winmm_real + 248]
le2_winmm_stub_31 ENDP
le2_winmm_stub_32 PROC
    jmp QWORD PTR [le2_winmm_real + 256]
le2_winmm_stub_32 ENDP
le2_winmm_stub_33 PROC
    jmp QWORD PTR [le2_winmm_real + 264]
le2_winmm_stub_33 ENDP
le2_winmm_stub_34 PROC
    jmp QWORD PTR [le2_winmm_real + 272]
le2_winmm_stub_34 ENDP
le2_winmm_stub_35 PROC
    jmp QWORD PTR [le2_winmm_real + 280]
le2_winmm_stub_35 ENDP
le2_winmm_stub_36 PROC
    jmp QWORD PTR [le2_winmm_real + 288]
le2_winmm_stub_36 ENDP
le2_winmm_stub_37 PROC
    jmp QWORD PTR [le2_winmm_real + 296]
le2_winmm_stub_37 ENDP
le2_winmm_stub_38 PROC
    jmp QWORD PTR [le2_winmm_real + 304]
le2_winmm_stub_38 ENDP
le2_winmm_stub_39 PROC
    jmp QWORD PTR [le2_winmm_real + 312]
le2_winmm_stub_39 ENDP
le2_winmm_stub_40 PROC
    jmp QWORD PTR [le2_winmm_real + 320]
le2_winmm_stub_40 ENDP
le2_winmm_stub_41 PROC
    jmp QWORD PTR [le2_winmm_real + 328]
le2_winmm_stub_41 ENDP
le2_winmm_stub_42 PROC
    jmp QWORD PTR [le2_winmm_real + 336]
le2_winmm_stub_42 ENDP
le2_winmm_stub_43 PROC
    jmp QWORD PTR [le2_winmm_real + 344]
le2_winmm_stub_43 ENDP
le2_winmm_stub_44 PROC
    jmp QWORD PTR [le2_winmm_real + 352]
le2_winmm_stub_44 ENDP
le2_winmm_stub_45 PROC
    jmp QWORD PTR [le2_winmm_real + 360]
le2_winmm_stub_45 ENDP
le2_winmm_stub_46 PROC
    jmp QWORD PTR [le2_winmm_real + 368]
le2_winmm_stub_46 ENDP
le2_winmm_stub_47 PROC
    jmp QWORD PTR [le2_winmm_real + 376]
le2_winmm_stub_47 ENDP
le2_winmm_stub_48 PROC
    jmp QWORD PTR [le2_winmm_real + 384]
le2_winmm_stub_48 ENDP
le2_winmm_stub_49 PROC
    jmp QWORD PTR [le2_winmm_real + 392]
le2_winmm_stub_49 ENDP
le2_winmm_stub_50 PROC
    jmp QWORD PTR [le2_winmm_real + 400]
le2_winmm_stub_50 ENDP
le2_winmm_stub_51 PROC
    jmp QWORD PTR [le2_winmm_real + 408]
le2_winmm_stub_51 ENDP
le2_winmm_stub_52 PROC
    jmp QWORD PTR [le2_winmm_real + 416]
le2_winmm_stub_52 ENDP
le2_winmm_stub_53 PROC
    jmp QWORD PTR [le2_winmm_real + 424]
le2_winmm_stub_53 ENDP
le2_winmm_stub_54 PROC
    jmp QWORD PTR [le2_winmm_real + 432]
le2_winmm_stub_54 ENDP
le2_winmm_stub_55 PROC
    jmp QWORD PTR [le2_winmm_real + 440]
le2_winmm_stub_55 ENDP
le2_winmm_stub_56 PROC
    jmp QWORD PTR [le2_winmm_real + 448]
le2_winmm_stub_56 ENDP
le2_winmm_stub_57 PROC
    jmp QWORD PTR [le2_winmm_real + 456]
le2_winmm_stub_57 ENDP
le2_winmm_stub_58 PROC
    jmp QWORD PTR [le2_winmm_real + 464]
le2_winmm_stub_58 ENDP
le2_winmm_stub_59 PROC
    jmp QWORD PTR [le2_winmm_real + 472]
le2_winmm_stub_59 ENDP
le2_winmm_stub_60 PROC
    jmp QWORD PTR [le2_winmm_real + 480]
le2_winmm_stub_60 ENDP
le2_winmm_stub_61 PROC
    jmp QWORD PTR [le2_winmm_real + 488]
le2_winmm_stub_61 ENDP
le2_winmm_stub_62 PROC
    jmp QWORD PTR [le2_winmm_real + 496]
le2_winmm_stub_62 ENDP
le2_winmm_stub_63 PROC
    jmp QWORD PTR [le2_winmm_real + 504]
le2_winmm_stub_63 ENDP
le2_winmm_stub_64 PROC
    jmp QWORD PTR [le2_winmm_real + 512]
le2_winmm_stub_64 ENDP
le2_winmm_stub_65 PROC
    jmp QWORD PTR [le2_winmm_real + 520]
le2_winmm_stub_65 ENDP
le2_winmm_stub_66 PROC
    jmp QWORD PTR [le2_winmm_real + 528]
le2_winmm_stub_66 ENDP
le2_winmm_stub_67 PROC
    jmp QWORD PTR [le2_winmm_real + 536]
le2_winmm_stub_67 ENDP
le2_winmm_stub_68 PROC
    jmp QWORD PTR [le2_winmm_real + 544]
le2_winmm_stub_68 ENDP
le2_winmm_stub_69 PROC
    jmp QWORD PTR [le2_winmm_real + 552]
le2_winmm_stub_69 ENDP
le2_winmm_stub_70 PROC
    jmp QWORD PTR [le2_winmm_real + 560]
le2_winmm_stub_70 ENDP
le2_winmm_stub_71 PROC
    jmp QWORD PTR [le2_winmm_real + 568]
le2_winmm_stub_71 ENDP
le2_winmm_stub_72 PROC
    jmp QWORD PTR [le2_winmm_real + 576]
le2_winmm_stub_72 ENDP
le2_winmm_stub_73 PROC
    jmp QWORD PTR [le2_winmm_real + 584]
le2_winmm_stub_73 ENDP
le2_winmm_stub_74 PROC
    jmp QWORD PTR [le2_winmm_real + 592]
le2_winmm_stub_74 ENDP
le2_winmm_stub_75 PROC
    jmp QWORD PTR [le2_winmm_real + 600]
le2_winmm_stub_75 ENDP
le2_winmm_stub_76 PROC
    jmp QWORD PTR [le2_winmm_real + 608]
le2_winmm_stub_76 ENDP
le2_winmm_stub_77 PROC
    jmp QWORD PTR [le2_winmm_real + 616]
le2_winmm_stub_77 ENDP
le2_winmm_stub_78 PROC
    jmp QWORD PTR [le2_winmm_real + 624]
le2_winmm_stub_78 ENDP
le2_winmm_stub_79 PROC
    jmp QWORD PTR [le2_winmm_real + 632]
le2_winmm_stub_79 ENDP
le2_winmm_stub_80 PROC
    jmp QWORD PTR [le2_winmm_real + 640]
le2_winmm_stub_80 ENDP
le2_winmm_stub_81 PROC
    jmp QWORD PTR [le2_winmm_real + 648]
le2_winmm_stub_81 ENDP
le2_winmm_stub_82 PROC
    jmp QWORD PTR [le2_winmm_real + 656]
le2_winmm_stub_82 ENDP
le2_winmm_stub_83 PROC
    jmp QWORD PTR [le2_winmm_real + 664]
le2_winmm_stub_83 ENDP
le2_winmm_stub_84 PROC
    jmp QWORD PTR [le2_winmm_real + 672]
le2_winmm_stub_84 ENDP
le2_winmm_stub_85 PROC
    jmp QWORD PTR [le2_winmm_real + 680]
le2_winmm_stub_85 ENDP
le2_winmm_stub_86 PROC
    jmp QWORD PTR [le2_winmm_real + 688]
le2_winmm_stub_86 ENDP
le2_winmm_stub_87 PROC
    jmp QWORD PTR [le2_winmm_real + 696]
le2_winmm_stub_87 ENDP
le2_winmm_stub_88 PROC
    jmp QWORD PTR [le2_winmm_real + 704]
le2_winmm_stub_88 ENDP
le2_winmm_stub_89 PROC
    jmp QWORD PTR [le2_winmm_real + 712]
le2_winmm_stub_89 ENDP
le2_winmm_stub_90 PROC
    jmp QWORD PTR [le2_winmm_real + 720]
le2_winmm_stub_90 ENDP
le2_winmm_stub_91 PROC
    jmp QWORD PTR [le2_winmm_real + 728]
le2_winmm_stub_91 ENDP
le2_winmm_stub_92 PROC
    jmp QWORD PTR [le2_winmm_real + 736]
le2_winmm_stub_92 ENDP
le2_winmm_stub_93 PROC
    jmp QWORD PTR [le2_winmm_real + 744]
le2_winmm_stub_93 ENDP
le2_winmm_stub_94 PROC
    jmp QWORD PTR [le2_winmm_real + 752]
le2_winmm_stub_94 ENDP
le2_winmm_stub_95 PROC
    jmp QWORD PTR [le2_winmm_real + 760]
le2_winmm_stub_95 ENDP
le2_winmm_stub_96 PROC
    jmp QWORD PTR [le2_winmm_real + 768]
le2_winmm_stub_96 ENDP
le2_winmm_stub_97 PROC
    jmp QWORD PTR [le2_winmm_real + 776]
le2_winmm_stub_97 ENDP
le2_winmm_stub_98 PROC
    jmp QWORD PTR [le2_winmm_real + 784]
le2_winmm_stub_98 ENDP
le2_winmm_stub_99 PROC
    jmp QWORD PTR [le2_winmm_real + 792]
le2_winmm_stub_99 ENDP
le2_winmm_stub_100 PROC
    jmp QWORD PTR [le2_winmm_real + 800]
le2_winmm_stub_100 ENDP
le2_winmm_stub_101 PROC
    jmp QWORD PTR [le2_winmm_real + 808]
le2_winmm_stub_101 ENDP
le2_winmm_stub_102 PROC
    jmp QWORD PTR [le2_winmm_real + 816]
le2_winmm_stub_102 ENDP
le2_winmm_stub_103 PROC
    jmp QWORD PTR [le2_winmm_real + 824]
le2_winmm_stub_103 ENDP
le2_winmm_stub_104 PROC
    jmp QWORD PTR [le2_winmm_real + 832]
le2_winmm_stub_104 ENDP
le2_winmm_stub_105 PROC
    jmp QWORD PTR [le2_winmm_real + 840]
le2_winmm_stub_105 ENDP
le2_winmm_stub_106 PROC
    jmp QWORD PTR [le2_winmm_real + 848]
le2_winmm_stub_106 ENDP
le2_winmm_stub_107 PROC
    jmp QWORD PTR [le2_winmm_real + 856]
le2_winmm_stub_107 ENDP
le2_winmm_stub_108 PROC
    jmp QWORD PTR [le2_winmm_real + 864]
le2_winmm_stub_108 ENDP
le2_winmm_stub_109 PROC
    jmp QWORD PTR [le2_winmm_real + 872]
le2_winmm_stub_109 ENDP
le2_winmm_stub_110 PROC
    jmp QWORD PTR [le2_winmm_real + 880]
le2_winmm_stub_110 ENDP
le2_winmm_stub_111 PROC
    jmp QWORD PTR [le2_winmm_real + 888]
le2_winmm_stub_111 ENDP
le2_winmm_stub_112 PROC
    jmp QWORD PTR [le2_winmm_real + 896]
le2_winmm_stub_112 ENDP
le2_winmm_stub_113 PROC
    jmp QWORD PTR [le2_winmm_real + 904]
le2_winmm_stub_113 ENDP
le2_winmm_stub_114 PROC
    jmp QWORD PTR [le2_winmm_real + 912]
le2_winmm_stub_114 ENDP
le2_winmm_stub_115 PROC
    jmp QWORD PTR [le2_winmm_real + 920]
le2_winmm_stub_115 ENDP
le2_winmm_stub_116 PROC
    jmp QWORD PTR [le2_winmm_real + 928]
le2_winmm_stub_116 ENDP
le2_winmm_stub_117 PROC
    jmp QWORD PTR [le2_winmm_real + 936]
le2_winmm_stub_117 ENDP
le2_winmm_stub_118 PROC
    jmp QWORD PTR [le2_winmm_real + 944]
le2_winmm_stub_118 ENDP
le2_winmm_stub_119 PROC
    jmp QWORD PTR [le2_winmm_real + 952]
le2_winmm_stub_119 ENDP
le2_winmm_stub_120 PROC
    jmp QWORD PTR [le2_winmm_real + 960]
le2_winmm_stub_120 ENDP
le2_winmm_stub_121 PROC
    jmp QWORD PTR [le2_winmm_real + 968]
le2_winmm_stub_121 ENDP
le2_winmm_stub_122 PROC
    jmp QWORD PTR [le2_winmm_real + 976]
le2_winmm_stub_122 ENDP
le2_winmm_stub_123 PROC
    jmp QWORD PTR [le2_winmm_real + 984]
le2_winmm_stub_123 ENDP
le2_winmm_stub_124 PROC
    jmp QWORD PTR [le2_winmm_real + 992]
le2_winmm_stub_124 ENDP
le2_winmm_stub_125 PROC
    jmp QWORD PTR [le2_winmm_real + 1000]
le2_winmm_stub_125 ENDP
le2_winmm_stub_126 PROC
    jmp QWORD PTR [le2_winmm_real + 1008]
le2_winmm_stub_126 ENDP
le2_winmm_stub_127 PROC
    jmp QWORD PTR [le2_winmm_real + 1016]
le2_winmm_stub_127 ENDP
le2_winmm_stub_128 PROC
    jmp QWORD PTR [le2_winmm_real + 1024]
le2_winmm_stub_128 ENDP
le2_winmm_stub_129 PROC
    jmp QWORD PTR [le2_winmm_real + 1032]
le2_winmm_stub_129 ENDP
le2_winmm_stub_130 PROC
    jmp QWORD PTR [le2_winmm_real + 1040]
le2_winmm_stub_130 ENDP
le2_winmm_stub_131 PROC
    jmp QWORD PTR [le2_winmm_real + 1048]
le2_winmm_stub_131 ENDP
le2_winmm_stub_132 PROC
    jmp QWORD PTR [le2_winmm_real + 1056]
le2_winmm_stub_132 ENDP
le2_winmm_stub_133 PROC
    jmp QWORD PTR [le2_winmm_real + 1064]
le2_winmm_stub_133 ENDP
le2_winmm_stub_134 PROC
    jmp QWORD PTR [le2_winmm_real + 1072]
le2_winmm_stub_134 ENDP
le2_winmm_stub_135 PROC
    jmp QWORD PTR [le2_winmm_real + 1080]
le2_winmm_stub_135 ENDP
le2_winmm_stub_136 PROC
    jmp QWORD PTR [le2_winmm_real + 1088]
le2_winmm_stub_136 ENDP
le2_winmm_stub_137 PROC
    jmp QWORD PTR [le2_winmm_real + 1096]
le2_winmm_stub_137 ENDP
le2_winmm_stub_138 PROC
    jmp QWORD PTR [le2_winmm_real + 1104]
le2_winmm_stub_138 ENDP
le2_winmm_stub_139 PROC
    jmp QWORD PTR [le2_winmm_real + 1112]
le2_winmm_stub_139 ENDP
le2_winmm_stub_140 PROC
    jmp QWORD PTR [le2_winmm_real + 1120]
le2_winmm_stub_140 ENDP
le2_winmm_stub_141 PROC
    jmp QWORD PTR [le2_winmm_real + 1128]
le2_winmm_stub_141 ENDP
le2_winmm_stub_142 PROC
    jmp QWORD PTR [le2_winmm_real + 1136]
le2_winmm_stub_142 ENDP
le2_winmm_stub_143 PROC
    jmp QWORD PTR [le2_winmm_real + 1144]
le2_winmm_stub_143 ENDP
le2_winmm_stub_144 PROC
    jmp QWORD PTR [le2_winmm_real + 1152]
le2_winmm_stub_144 ENDP
le2_winmm_stub_145 PROC
    jmp QWORD PTR [le2_winmm_real + 1160]
le2_winmm_stub_145 ENDP
le2_winmm_stub_146 PROC
    jmp QWORD PTR [le2_winmm_real + 1168]
le2_winmm_stub_146 ENDP
le2_winmm_stub_147 PROC
    jmp QWORD PTR [le2_winmm_real + 1176]
le2_winmm_stub_147 ENDP
le2_winmm_stub_148 PROC
    jmp QWORD PTR [le2_winmm_real + 1184]
le2_winmm_stub_148 ENDP
le2_winmm_stub_149 PROC
    jmp QWORD PTR [le2_winmm_real + 1192]
le2_winmm_stub_149 ENDP
le2_winmm_stub_150 PROC
    jmp QWORD PTR [le2_winmm_real + 1200]
le2_winmm_stub_150 ENDP
le2_winmm_stub_151 PROC
    jmp QWORD PTR [le2_winmm_real + 1208]
le2_winmm_stub_151 ENDP
le2_winmm_stub_152 PROC
    jmp QWORD PTR [le2_winmm_real + 1216]
le2_winmm_stub_152 ENDP
le2_winmm_stub_153 PROC
    jmp QWORD PTR [le2_winmm_real + 1224]
le2_winmm_stub_153 ENDP
le2_winmm_stub_154 PROC
    jmp QWORD PTR [le2_winmm_real + 1232]
le2_winmm_stub_154 ENDP
le2_winmm_stub_155 PROC
    jmp QWORD PTR [le2_winmm_real + 1240]
le2_winmm_stub_155 ENDP
le2_winmm_stub_156 PROC
    jmp QWORD PTR [le2_winmm_real + 1248]
le2_winmm_stub_156 ENDP
le2_winmm_stub_157 PROC
    jmp QWORD PTR [le2_winmm_real + 1256]
le2_winmm_stub_157 ENDP
le2_winmm_stub_158 PROC
    jmp QWORD PTR [le2_winmm_real + 1264]
le2_winmm_stub_158 ENDP
le2_winmm_stub_159 PROC
    jmp QWORD PTR [le2_winmm_real + 1272]
le2_winmm_stub_159 ENDP
le2_winmm_stub_160 PROC
    jmp QWORD PTR [le2_winmm_real + 1280]
le2_winmm_stub_160 ENDP
le2_winmm_stub_161 PROC
    jmp QWORD PTR [le2_winmm_real + 1288]
le2_winmm_stub_161 ENDP
le2_winmm_stub_162 PROC
    jmp QWORD PTR [le2_winmm_real + 1296]
le2_winmm_stub_162 ENDP
le2_winmm_stub_163 PROC
    jmp QWORD PTR [le2_winmm_real + 1304]
le2_winmm_stub_163 ENDP
le2_winmm_stub_164 PROC
    jmp QWORD PTR [le2_winmm_real + 1312]
le2_winmm_stub_164 ENDP
le2_winmm_stub_165 PROC
    jmp QWORD PTR [le2_winmm_real + 1320]
le2_winmm_stub_165 ENDP
le2_winmm_stub_166 PROC
    jmp QWORD PTR [le2_winmm_real + 1328]
le2_winmm_stub_166 ENDP
le2_winmm_stub_167 PROC
    jmp QWORD PTR [le2_winmm_real + 1336]
le2_winmm_stub_167 ENDP
le2_winmm_stub_168 PROC
    jmp QWORD PTR [le2_winmm_real + 1344]
le2_winmm_stub_168 ENDP
le2_winmm_stub_169 PROC
    jmp QWORD PTR [le2_winmm_real + 1352]
le2_winmm_stub_169 ENDP
le2_winmm_stub_170 PROC
    jmp QWORD PTR [le2_winmm_real + 1360]
le2_winmm_stub_170 ENDP
le2_winmm_stub_171 PROC
    jmp QWORD PTR [le2_winmm_real + 1368]
le2_winmm_stub_171 ENDP
le2_winmm_stub_172 PROC
    jmp QWORD PTR [le2_winmm_real + 1376]
le2_winmm_stub_172 ENDP
le2_winmm_stub_173 PROC
    jmp QWORD PTR [le2_winmm_real + 1384]
le2_winmm_stub_173 ENDP
le2_winmm_stub_174 PROC
    jmp QWORD PTR [le2_winmm_real + 1392]
le2_winmm_stub_174 ENDP
le2_winmm_stub_175 PROC
    jmp QWORD PTR [le2_winmm_real + 1400]
le2_winmm_stub_175 ENDP
le2_winmm_stub_176 PROC
    jmp QWORD PTR [le2_winmm_real + 1408]
le2_winmm_stub_176 ENDP
le2_winmm_stub_177 PROC
    jmp QWORD PTR [le2_winmm_real + 1416]
le2_winmm_stub_177 ENDP
le2_winmm_stub_178 PROC
    jmp QWORD PTR [le2_winmm_real + 1424]
le2_winmm_stub_178 ENDP
le2_winmm_stub_179 PROC
    jmp QWORD PTR [le2_winmm_real + 1432]
le2_winmm_stub_179 ENDP
le2_winmm_stub_180 PROC
    jmp QWORD PTR [le2_winmm_real + 1440]
le2_winmm_stub_180 ENDP

STUB MACRO name
le2_stub_&name& PROC FRAME
    sub rsp, 0C8h
    .allocstack 0C8h
    .endprolog
    mov QWORD PTR [rsp+20h], rcx
    mov QWORD PTR [rsp+28h], rdx
    mov QWORD PTR [rsp+30h], r8
    mov QWORD PTR [rsp+38h], r9
    mov QWORD PTR [rsp+0A0h], rax
    mov QWORD PTR [rsp+0A8h], r10
    mov QWORD PTR [rsp+0B0h], r11
    movaps XMMWORD PTR [rsp+040h], xmm0
    movaps XMMWORD PTR [rsp+050h], xmm1
    movaps XMMWORD PTR [rsp+060h], xmm2
    movaps XMMWORD PTR [rsp+070h], xmm3
    movaps XMMWORD PTR [rsp+080h], xmm4
    movaps XMMWORD PTR [rsp+090h], xmm5
    lea rcx, [rsp+20h]
    lea rdx, [rsp+0C8h]
    call le2_on_&name&
    movaps xmm0, XMMWORD PTR [rsp+040h]
    movaps xmm1, XMMWORD PTR [rsp+050h]
    movaps xmm2, XMMWORD PTR [rsp+060h]
    movaps xmm3, XMMWORD PTR [rsp+070h]
    movaps xmm4, XMMWORD PTR [rsp+080h]
    movaps xmm5, XMMWORD PTR [rsp+090h]
    mov rcx, QWORD PTR [rsp+20h]
    mov rdx, QWORD PTR [rsp+28h]
    mov r8, QWORD PTR [rsp+30h]
    mov r9, QWORD PTR [rsp+38h]
    mov rax, QWORD PTR [rsp+0A0h]
    mov r10, QWORD PTR [rsp+0A8h]
    mov r11, QWORD PTR [rsp+0B0h]
    add rsp, 0C8h
    jmp QWORD PTR [le2_original_&name&]
le2_stub_&name& ENDP
ENDM

STUB event_a
STUB event_b
STUB kill

END
