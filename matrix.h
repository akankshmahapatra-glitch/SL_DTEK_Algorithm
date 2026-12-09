/*
 * sl_adjacency.c  -  Tunnelbana adjacency matrix, 100 physical stations (no repeats).
 * Generated from SL GTFS Regional (Trafiklab, feed_version 2026-11-30),
 * weekday service of 2026-12-02.
 *
 * Station order = station_lookup[] with every repeat removed (first occurrence kept).
 * order_to_station[] below converts a station_lookup index into this order.
 *
 * adjacency[from][to] = minutes from departing 'from' to departing 'to'
 *                       (running time + the stop at 'to'), median over all
 *                       trains that day, rounded to whole minutes.
 *                       0 = no direct connection (or from == to).
 *
 * Read it as: adjacency[0][1] == 2  ->  Hjulsta to Tensta takes 2 minutes.
 * A few pairs differ by direction (e.g. Akalla->Husby 2, Husby->Akalla 3;
 *                       11 such pairs, mostly next to a terminus),
 * so do not assume adjacency[a][b] == adjacency[b][a].
 *
 * Only the non-zero entries are written out; C fills every element you
 * do not mention with 0, so each row is still a full array of 100.
 */

#define NUM_PHYS_STATIONS 100

/* order_to_station[i]: converts an index of station_lookup[] (order.c, 0-171)
 * into this file's physical station index (0-99), used by adjacency[][].
 * Repeated stations map to the same value, e.g. T-Centralen 12, 24, 30, 58,
 * 90, 122, 157 all give 12. Station names: see station_lookup[] in order.c. */
#define NUM_ORDER_ENTRIES 172

const unsigned char order_to_station[NUM_ORDER_ENTRIES] = {

    // LINE 10: indices 0-13
      0,   //   0 Hjulsta
      1,   //   1 Tensta
      2,   //   2 Rinkeby
      3,   //   3 Rissne
      4,   //   4 Duvbo
      5,   //   5 Sundbybergs centrum
      6,   //   6 Solna strand
      7,   //   7 Huvudsta
      8,   //   8 Västra skogen
      9,   //   9 Stadshagen
     10,   //  10 Fridhemsplan
     11,   //  11 Rådhuset
     12,   //  12 T-Centralen
     13,   //  13 Kungsträdgården

    // LINE 11: indices 14-25
     14,   //  14 Akalla
     15,   //  15 Husby
     16,   //  16 Kista
     17,   //  17 Hallonbergen
     18,   //  18 Näckrosen
     19,   //  19 Solna centrum
      8,   //  20 Västra skogen (repeat)
      9,   //  21 Stadshagen (repeat)
     10,   //  22 Fridhemsplan (repeat)
     11,   //  23 Rådhuset (repeat)
     12,   //  24 T-Centralen (repeat)
     13,   //  25 Kungsträdgården (repeat)

    // LINE 13: indices 26-50
     20,   //  26 Ropsten
     21,   //  27 Gärdet
     22,   //  28 Karlaplan
     23,   //  29 Östermalmstorg
     12,   //  30 T-Centralen (repeat)
     24,   //  31 Gamla stan
     25,   //  32 Slussen
     26,   //  33 Mariatorget
     27,   //  34 Zinkensdamm
     28,   //  35 Hornstull
     29,   //  36 Liljeholmen
     30,   //  37 Aspudden
     31,   //  38 Örnsberg
     32,   //  39 Axelsberg
     33,   //  40 Mälarhöjden
     34,   //  41 Bredäng
     35,   //  42 Sätra
     36,   //  43 Skärholmen
     37,   //  44 Vårberg
     38,   //  45 Vårby gård
     39,   //  46 Masmo
     40,   //  47 Fittja
     41,   //  48 Alby
     42,   //  49 Hallunda
     43,   //  50 Norsborg

    // LINE 14: indices 51-69
     44,   //  51 Mörby centrum
     45,   //  52 Danderyds sjukhus
     46,   //  53 Bergshamra
     47,   //  54 Universitetet
     48,   //  55 Tekniska högskolan
     49,   //  56 Stadion
     23,   //  57 Östermalmstorg (repeat)
     12,   //  58 T-Centralen (repeat)
     24,   //  59 Gamla stan (repeat)
     25,   //  60 Slussen (repeat)
     26,   //  61 Mariatorget (repeat)
     27,   //  62 Zinkensdamm (repeat)
     28,   //  63 Hornstull (repeat)
     29,   //  64 Liljeholmen (repeat)
     50,   //  65 Midsommarkransen
     51,   //  66 Telefonplan
     52,   //  67 Hägerstensåsen
     53,   //  68 Västertorp
     54,   //  69 Fruängen

    // LINE 17: indices 70-101
     55,   //  70 Hässelby strand
     56,   //  71 Hässelby gård
     57,   //  72 Johannelund
     58,   //  73 Vällingby
     59,   //  74 Råcksta
     60,   //  75 Blackeberg
     61,   //  76 Islandstorget
     62,   //  77 Ängbyplan
     63,   //  78 Åkeshov
     64,   //  79 Brommaplan
     65,   //  80 Abrahamsberg
     66,   //  81 Stora mossen
     67,   //  82 Alvik
     68,   //  83 Kristineberg
     69,   //  84 Thorildsplan
     10,   //  85 Fridhemsplan (repeat)
     70,   //  86 S:t Eriksplan
     71,   //  87 Odenplan
     72,   //  88 Rådmansgatan
     73,   //  89 Hötorget
     12,   //  90 T-Centralen (repeat)
     24,   //  91 Gamla stan (repeat)
     25,   //  92 Slussen (repeat)
     74,   //  93 Medborgarplatsen
     75,   //  94 Skanstull
     76,   //  95 Gullmarsplan
     77,   //  96 Skärmarbrink
     78,   //  97 Hammarbyhöjden
     79,   //  98 Björkhagen
     80,   //  99 Kärrtorp
     81,   // 100 Bagarmossen
     82,   // 101 Skarpnäck

    // LINE 18: indices 102-136
     55,   // 102 Hässelby strand (repeat)
     56,   // 103 Hässelby gård (repeat)
     57,   // 104 Johannelund (repeat)
     58,   // 105 Vällingby (repeat)
     59,   // 106 Råcksta (repeat)
     60,   // 107 Blackeberg (repeat)
     61,   // 108 Islandstorget (repeat)
     62,   // 109 Ängbyplan (repeat)
     63,   // 110 Åkeshov (repeat)
     64,   // 111 Brommaplan (repeat)
     65,   // 112 Abrahamsberg (repeat)
     66,   // 113 Stora mossen (repeat)
     67,   // 114 Alvik (repeat)
     68,   // 115 Kristineberg (repeat)
     69,   // 116 Thorildsplan (repeat)
     10,   // 117 Fridhemsplan (repeat)
     70,   // 118 S:t Eriksplan (repeat)
     71,   // 119 Odenplan (repeat)
     72,   // 120 Rådmansgatan (repeat)
     73,   // 121 Hötorget (repeat)
     12,   // 122 T-Centralen (repeat)
     24,   // 123 Gamla stan (repeat)
     25,   // 124 Slussen (repeat)
     74,   // 125 Medborgarplatsen (repeat)
     75,   // 126 Skanstull (repeat)
     76,   // 127 Gullmarsplan (repeat)
     77,   // 128 Skärmarbrink (repeat)
     83,   // 129 Blåsut
     84,   // 130 Sandsborg
     85,   // 131 Skogskyrkogården
     86,   // 132 Tallkrogen
     87,   // 133 Gubbängen
     88,   // 134 Hökarängen
     89,   // 135 Farsta
     90,   // 136 Farsta strand

    // LINE 19: indices 137-171
     55,   // 137 Hässelby strand (repeat)
     56,   // 138 Hässelby gård (repeat)
     57,   // 139 Johannelund (repeat)
     58,   // 140 Vällingby (repeat)
     59,   // 141 Råcksta (repeat)
     60,   // 142 Blackeberg (repeat)
     61,   // 143 Islandstorget (repeat)
     62,   // 144 Ängbyplan (repeat)
     63,   // 145 Åkeshov (repeat)
     64,   // 146 Brommaplan (repeat)
     65,   // 147 Abrahamsberg (repeat)
     66,   // 148 Stora mossen (repeat)
     67,   // 149 Alvik (repeat)
     68,   // 150 Kristineberg (repeat)
     69,   // 151 Thorildsplan (repeat)
     10,   // 152 Fridhemsplan (repeat)
     70,   // 153 S:t Eriksplan (repeat)
     71,   // 154 Odenplan (repeat)
     72,   // 155 Rådmansgatan (repeat)
     73,   // 156 Hötorget (repeat)
     12,   // 157 T-Centralen (repeat)
     24,   // 158 Gamla stan (repeat)
     25,   // 159 Slussen (repeat)
     74,   // 160 Medborgarplatsen (repeat)
     75,   // 161 Skanstull (repeat)
     76,   // 162 Gullmarsplan (repeat)
     91,   // 163 Globen
     92,   // 164 Enskede gård
     93,   // 165 Sockenplan
     94,   // 166 Svedmyra
     95,   // 167 Stureby
     96,   // 168 Bandhagen
     97,   // 169 Högdalen
     98,   // 170 Rågsved
     99,   // 171 Hagsätra
};

const unsigned char adjacency[NUM_PHYS_STATIONS][NUM_PHYS_STATIONS] = {
    /*  0 Hjulsta             */ [0] = { [1] = 2 },                                 // Tensta
    /*  1 Tensta              */ [1] = { [0] = 1, [2] = 2 },                        // Hjulsta, Rinkeby
    /*  2 Rinkeby             */ [2] = { [1] = 2, [3] = 2 },                        // Tensta, Rissne
    /*  3 Rissne              */ [3] = { [2] = 2, [4] = 2 },                        // Rinkeby, Duvbo
    /*  4 Duvbo               */ [4] = { [3] = 2, [5] = 2 },                        // Rissne, Sundbybergs centrum
    /*  5 Sundbybergs centrum */ [5] = { [4] = 2, [6] = 2 },                        // Duvbo, Solna strand
    /*  6 Solna strand        */ [6] = { [5] = 2, [7] = 2 },                        // Sundbybergs centrum, Huvudsta
    /*  7 Huvudsta            */ [7] = { [6] = 2, [8] = 2 },                        // Solna strand, Västra skogen
    /*  8 Västra skogen       */ [8] = { [7] = 2, [9] = 2, [19] = 2 },              // Huvudsta, Stadshagen, Solna centrum
    /*  9 Stadshagen          */ [9] = { [8] = 2, [10] = 2 },                       // Västra skogen, Fridhemsplan
    /* 10 Fridhemsplan        */ [10] = { [9] = 2, [11] = 2, [69] = 2, [70] = 2 },   // Stadshagen, Rådhuset, Thorildsplan, S:t Eriksplan
    /* 11 Rådhuset            */ [11] = { [10] = 2, [12] = 2 },                      // Fridhemsplan, T-Centralen
    /* 12 T-Centralen         */ [12] = { [11] = 2, [13] = 1, [23] = 2, [24] = 2, [73] = 1 }, // Rådhuset, Kungsträdgården, Östermalmstorg, Gamla stan, Hötorget
    /* 13 Kungsträdgården     */ [13] = { [12] = 2 },                                // T-Centralen
    /* 14 Akalla              */ [14] = { [15] = 2 },                                // Husby
    /* 15 Husby               */ [15] = { [14] = 3, [16] = 2 },                      // Akalla, Kista
    /* 16 Kista               */ [16] = { [15] = 2, [17] = 4 },                      // Husby, Hallonbergen
    /* 17 Hallonbergen        */ [17] = { [16] = 4, [18] = 2 },                      // Kista, Näckrosen
    /* 18 Näckrosen           */ [18] = { [17] = 2, [19] = 2 },                      // Hallonbergen, Solna centrum
    /* 19 Solna centrum       */ [19] = { [8] = 2, [18] = 2 },                       // Västra skogen, Näckrosen
    /* 20 Ropsten             */ [20] = { [21] = 2 },                                // Gärdet
    /* 21 Gärdet              */ [21] = { [20] = 2, [22] = 2 },                      // Ropsten, Karlaplan
    /* 22 Karlaplan           */ [22] = { [21] = 2, [23] = 2 },                      // Gärdet, Östermalmstorg
    /* 23 Östermalmstorg      */ [23] = { [12] = 2, [22] = 2, [49] = 2 },            // T-Centralen, Karlaplan, Stadion
    /* 24 Gamla stan          */ [24] = { [12] = 2, [25] = 2 },                      // T-Centralen, Slussen
    /* 25 Slussen             */ [25] = { [24] = 2, [26] = 2, [74] = 1 },            // Gamla stan, Mariatorget, Medborgarplatsen
    /* 26 Mariatorget         */ [26] = { [25] = 2, [27] = 1 },                      // Slussen, Zinkensdamm
    /* 27 Zinkensdamm         */ [27] = { [26] = 2, [28] = 2 },                      // Mariatorget, Hornstull
    /* 28 Hornstull           */ [28] = { [27] = 2, [29] = 2 },                      // Zinkensdamm, Liljeholmen
    /* 29 Liljeholmen         */ [29] = { [28] = 2, [30] = 2, [50] = 2 },            // Hornstull, Aspudden, Midsommarkransen
    /* 30 Aspudden            */ [30] = { [29] = 2, [31] = 2 },                      // Liljeholmen, Örnsberg
    /* 31 Örnsberg            */ [31] = { [30] = 2, [32] = 2 },                      // Aspudden, Axelsberg
    /* 32 Axelsberg           */ [32] = { [31] = 2, [33] = 2 },                      // Örnsberg, Mälarhöjden
    /* 33 Mälarhöjden         */ [33] = { [32] = 2, [34] = 2 },                      // Axelsberg, Bredäng
    /* 34 Bredäng             */ [34] = { [33] = 2, [35] = 2 },                      // Mälarhöjden, Sätra
    /* 35 Sätra               */ [35] = { [34] = 2, [36] = 2 },                      // Bredäng, Skärholmen
    /* 36 Skärholmen          */ [36] = { [35] = 2, [37] = 2 },                      // Sätra, Vårberg
    /* 37 Vårberg             */ [37] = { [36] = 2, [38] = 2 },                      // Skärholmen, Vårby gård
    /* 38 Vårby gård          */ [38] = { [37] = 2, [39] = 2 },                      // Vårberg, Masmo
    /* 39 Masmo               */ [39] = { [38] = 2, [40] = 2 },                      // Vårby gård, Fittja
    /* 40 Fittja              */ [40] = { [39] = 2, [41] = 2 },                      // Masmo, Alby
    /* 41 Alby                */ [41] = { [40] = 2, [42] = 2 },                      // Fittja, Hallunda
    /* 42 Hallunda            */ [42] = { [41] = 2, [43] = 1 },                      // Alby, Norsborg
    /* 43 Norsborg            */ [43] = { [42] = 1 },                                // Hallunda
    /* 44 Mörby centrum       */ [44] = { [45] = 2 },                                // Danderyds sjukhus
    /* 45 Danderyds sjukhus   */ [45] = { [44] = 1, [46] = 2 },                      // Mörby centrum, Bergshamra
    /* 46 Bergshamra          */ [46] = { [45] = 2, [47] = 2 },                      // Danderyds sjukhus, Universitetet
    /* 47 Universitetet       */ [47] = { [46] = 2, [48] = 3 },                      // Bergshamra, Tekniska högskolan
    /* 48 Tekniska högskolan  */ [48] = { [47] = 3, [49] = 2 },                      // Universitetet, Stadion
    /* 49 Stadion             */ [49] = { [23] = 2, [48] = 2 },                      // Östermalmstorg, Tekniska högskolan
    /* 50 Midsommarkransen    */ [50] = { [29] = 2, [51] = 2 },                      // Liljeholmen, Telefonplan
    /* 51 Telefonplan         */ [51] = { [50] = 2, [52] = 2 },                      // Midsommarkransen, Hägerstensåsen
    /* 52 Hägerstensåsen      */ [52] = { [51] = 2, [53] = 2 },                      // Telefonplan, Västertorp
    /* 53 Västertorp          */ [53] = { [52] = 2, [54] = 1 },                      // Hägerstensåsen, Fruängen
    /* 54 Fruängen            */ [54] = { [53] = 1 },                                // Västertorp
    /* 55 Hässelby strand     */ [55] = { [56] = 2 },                                // Hässelby gård
    /* 56 Hässelby gård       */ [56] = { [55] = 1, [57] = 2 },                      // Hässelby strand, Johannelund
    /* 57 Johannelund         */ [57] = { [56] = 2, [58] = 2 },                      // Hässelby gård, Vällingby
    /* 58 Vällingby           */ [58] = { [57] = 2, [59] = 2 },                      // Johannelund, Råcksta
    /* 59 Råcksta             */ [59] = { [58] = 2, [60] = 1 },                      // Vällingby, Blackeberg
    /* 60 Blackeberg          */ [60] = { [59] = 1, [61] = 2 },                      // Råcksta, Islandstorget
    /* 61 Islandstorget       */ [61] = { [60] = 2, [62] = 2 },                      // Blackeberg, Ängbyplan
    /* 62 Ängbyplan           */ [62] = { [61] = 2, [63] = 2 },                      // Islandstorget, Åkeshov
    /* 63 Åkeshov             */ [63] = { [62] = 2, [64] = 2 },                      // Ängbyplan, Brommaplan
    /* 64 Brommaplan          */ [64] = { [63] = 2, [65] = 2 },                      // Åkeshov, Abrahamsberg
    /* 65 Abrahamsberg        */ [65] = { [64] = 2, [66] = 1 },                      // Brommaplan, Stora mossen
    /* 66 Stora mossen        */ [66] = { [65] = 1, [67] = 2 },                      // Abrahamsberg, Alvik
    /* 67 Alvik               */ [67] = { [66] = 2, [68] = 2 },                      // Stora mossen, Kristineberg
    /* 68 Kristineberg        */ [68] = { [67] = 2, [69] = 1 },                      // Alvik, Thorildsplan
    /* 69 Thorildsplan        */ [69] = { [10] = 2, [68] = 1 },                      // Fridhemsplan, Kristineberg
    /* 70 S:t Eriksplan       */ [70] = { [10] = 2, [71] = 2 },                      // Fridhemsplan, Odenplan
    /* 71 Odenplan            */ [71] = { [70] = 2, [72] = 2 },                      // S:t Eriksplan, Rådmansgatan
    /* 72 Rådmansgatan        */ [72] = { [71] = 2, [73] = 2 },                      // Odenplan, Hötorget
    /* 73 Hötorget            */ [73] = { [12] = 2, [72] = 2 },                      // T-Centralen, Rådmansgatan
    /* 74 Medborgarplatsen    */ [74] = { [25] = 2, [75] = 2 },                      // Slussen, Skanstull
    /* 75 Skanstull           */ [75] = { [74] = 2, [76] = 2 },                      // Medborgarplatsen, Gullmarsplan
    /* 76 Gullmarsplan        */ [76] = { [75] = 2, [77] = 2, [91] = 2 },            // Skanstull, Skärmarbrink, Globen
    /* 77 Skärmarbrink        */ [77] = { [76] = 2, [78] = 2, [83] = 2 },            // Gullmarsplan, Hammarbyhöjden, Blåsut
    /* 78 Hammarbyhöjden      */ [78] = { [77] = 2, [79] = 2 },                      // Skärmarbrink, Björkhagen
    /* 79 Björkhagen          */ [79] = { [78] = 2, [80] = 2 },                      // Hammarbyhöjden, Kärrtorp
    /* 80 Kärrtorp            */ [80] = { [79] = 1, [81] = 2 },                      // Björkhagen, Bagarmossen
    /* 81 Bagarmossen         */ [81] = { [80] = 2, [82] = 1 },                      // Kärrtorp, Skarpnäck
    /* 82 Skarpnäck           */ [82] = { [81] = 2 },                                // Bagarmossen
    /* 83 Blåsut              */ [83] = { [77] = 2, [84] = 1 },                      // Skärmarbrink, Sandsborg
    /* 84 Sandsborg           */ [84] = { [83] = 1, [85] = 2 },                      // Blåsut, Skogskyrkogården
    /* 85 Skogskyrkogården    */ [85] = { [84] = 2, [86] = 2 },                      // Sandsborg, Tallkrogen
    /* 86 Tallkrogen          */ [86] = { [85] = 2, [87] = 2 },                      // Skogskyrkogården, Gubbängen
    /* 87 Gubbängen           */ [87] = { [86] = 2, [88] = 1 },                      // Tallkrogen, Hökarängen
    /* 88 Hökarängen          */ [88] = { [87] = 1, [89] = 2 },                      // Gubbängen, Farsta
    /* 89 Farsta              */ [89] = { [88] = 2, [90] = 1 },                      // Hökarängen, Farsta strand
    /* 90 Farsta strand       */ [90] = { [89] = 2 },                                // Farsta
    /* 91 Globen              */ [91] = { [76] = 2, [92] = 2 },                      // Gullmarsplan, Enskede gård
    /* 92 Enskede gård        */ [92] = { [91] = 2, [93] = 2 },                      // Globen, Sockenplan
    /* 93 Sockenplan          */ [93] = { [92] = 2, [94] = 1 },                      // Enskede gård, Svedmyra
    /* 94 Svedmyra            */ [94] = { [93] = 1, [95] = 1 },                      // Sockenplan, Stureby
    /* 95 Stureby             */ [95] = { [94] = 1, [96] = 2 },                      // Svedmyra, Bandhagen
    /* 96 Bandhagen           */ [96] = { [95] = 2, [97] = 2 },                      // Stureby, Högdalen
    /* 97 Högdalen            */ [97] = { [96] = 2, [98] = 2 },                      // Bandhagen, Rågsved
    /* 98 Rågsved             */ [98] = { [97] = 2, [99] = 2 },                      // Högdalen, Hagsätra
    /* 99 Hagsätra            */ [99] = { [98] = 2 },                                // Rågsved
};
