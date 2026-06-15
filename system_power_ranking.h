/* 
 * File:   system_power_ranking.h
 * Author: LELMS403
 *
 * Created on 23 maggio 2016, 16.25
 */

#ifndef SYSTEM_POWER_RANKING_H
#define	SYSTEM_POWER_RANKING_H

#ifdef	__cplusplus
extern "C"
{
#endif

    #include <stdint.h>

    void SYS_POW_RANK_init ();              //< init function - to be called once
    
    uint8_t SYS_POW_RANK_get_class ();      //< give back system power class
    typedef enum 
    {
        SYSTEM_NORMAL_POWER = 1,
        SYSTEM_LOW_POWER,
        SYSTEM_HIGH_POWER,
        SYSTEM_AB_NORMAL_POWER,

        LAST_POWER_VALUE
    }e_sys_pow_ranking;
    
    uint16_t SYS_POW_RANK_get_peak_value();  //< give back current supply votlage
    void SYS_POW_RANK_run ();               //< to be put on the main loop
    
    void SYS_POW_RANK_ee ();    //< ee values wr rqst.
    
//conversione ADC to voltage value --------------------------------------------
#define VOLT_100	278
#define VOLT_101	280
#define VOLT_102	283
#define VOLT_103	286
#define VOLT_104	289
#define VOLT_105	292
#define VOLT_106	294
#define VOLT_107	297
#define VOLT_108	300
#define VOLT_109	303
#define VOLT_110	306
#define VOLT_111	309
#define VOLT_112	312
#define VOLT_113	314
#define VOLT_114	317
#define VOLT_115	320
#define VOLT_116	323
#define VOLT_117	326
#define VOLT_118	329
#define VOLT_119	332
#define VOLT_120	335
#define VOLT_121	337
#define VOLT_122	340
#define VOLT_123	343
#define VOLT_124	346
#define VOLT_125	349
#define VOLT_126	352
#define VOLT_127	355
#define VOLT_128	358
#define VOLT_129	360
#define VOLT_130	363
#define VOLT_131	366
#define VOLT_132	369
#define VOLT_133	372
#define VOLT_134	374
#define VOLT_135	377
#define VOLT_136	380
#define VOLT_137	384
#define VOLT_138	386
#define VOLT_139	389
#define VOLT_140	392
#define VOLT_141	394
#define VOLT_142	397
#define VOLT_143	400
#define VOLT_144	403
#define VOLT_145	406
#define VOLT_146	408
#define VOLT_147	412
#define VOLT_148	415
#define VOLT_149	417
#define VOLT_150	420
#define VOLT_151	423
#define VOLT_152	426
#define VOLT_153	429
#define VOLT_154	432
#define VOLT_155	435
#define VOLT_156	437
#define VOLT_157	440
#define VOLT_158	443
#define VOLT_159	446
#define VOLT_160	449
#define VOLT_161	450
#define VOLT_162	455
#define VOLT_163	457
#define VOLT_164	460
#define VOLT_165	463
#define VOLT_166	466
#define VOLT_167	469
#define VOLT_168	472
#define VOLT_169	474
#define VOLT_170	477
#define VOLT_171	481
#define VOLT_172	483
#define VOLT_173	486
#define VOLT_174	489
#define VOLT_175	492
#define VOLT_176	495
#define VOLT_177	498
#define VOLT_178	500
#define VOLT_179	503
#define VOLT_180	506
#define VOLT_181	509
#define VOLT_182	512
#define VOLT_183	515
#define VOLT_184	518
#define VOLT_185	521
#define VOLT_186	524
#define VOLT_187	526
#define VOLT_188	529
#define VOLT_189	532
#define VOLT_190	535
#define VOLT_191	538
#define VOLT_192	541
#define VOLT_193	544
#define VOLT_194	547
#define VOLT_195	549
#define VOLT_196	552
#define VOLT_197	554
#define VOLT_198	558
#define VOLT_199	560
#define VOLT_200	564
#define VOLT_201	567
#define VOLT_202	570
#define VOLT_203	572
#define VOLT_204	575
#define VOLT_205	578
#define VOLT_206	581
#define VOLT_207	584
#define VOLT_208	587
#define VOLT_209	590
#define VOLT_210	593
#define VOLT_211	595
#define VOLT_212	599
#define VOLT_213	601
#define VOLT_214	604
#define VOLT_215	607
#define VOLT_216	610
#define VOLT_217	613
#define VOLT_218	616
#define VOLT_219	619
#define VOLT_220	622
#define VOLT_221	625
#define VOLT_222	627
#define VOLT_223	630
#define VOLT_224	633
#define VOLT_225	635
#define VOLT_226	640
#define VOLT_227	644
#define VOLT_228	644
#define VOLT_229	648
#define VOLT_230	650
#define VOLT_231	653
#define VOLT_232	656
#define VOLT_233	658
#define VOLT_234	663
#define VOLT_235	665
#define VOLT_236	667
#define VOLT_237	671
#define VOLT_238	674
#define VOLT_239	677
#define VOLT_240	680
#define VOLT_241	683
#define VOLT_242	685
#define VOLT_243	688
#define VOLT_244	690
#define VOLT_245	694
#define VOLT_246	697
#define VOLT_247	700
#define VOLT_248	702
#define VOLT_249	705
#define VOLT_250	708
#define VOLT_251	711
#define VOLT_252	714
#define VOLT_253	717
#define VOLT_254	720
#define VOLT_255	723
#define VOLT_256	725
#define VOLT_257	728
#define VOLT_258	731
#define VOLT_259	734
#define VOLT_260	737
#define VOLT_261	740
#define VOLT_262	743
#define VOLT_263	746
#define VOLT_264	748
#define VOLT_265	751
#define VOLT_266	754
#define VOLT_267	757
#define VOLT_268	760
#define VOLT_269	763
#define VOLT_270	766

//-----------------------------------------------------------------------------    
    
#ifdef	__cplusplus
}
#endif

#endif	/* SYSTEM_POWER_RANKING_H */
