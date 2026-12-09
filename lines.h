/*
 * sl_station_lines.c  -  which Tunnelbana lines stop at each physical station.
 *
 * Row order = the 100 physical stations, identical to station_names[] and
 * adjacency[] in sl_adjacency.c (station_lookup with repeats removed).
 *
 * station_lines[station][slot] = 1 if that line stops there, 0 if not.
 * Slot -> line number via line_number[]:
 *     slot:  0   1   2   3   4   5   6
 *     line: 10  11  13  14  17  18  19
 */

#ifndef NUM_PHYS_STATIONS
#define NUM_PHYS_STATIONS 100
#endif
#define NUM_LINES 7

const unsigned char line_number[NUM_LINES] = { 10, 11, 13, 14, 17, 18, 19 };

const unsigned char station_lines[NUM_PHYS_STATIONS][NUM_LINES] = {
    /*                              10 11  13  14  17  18  19 */
    /*  0 Hjulsta              */ { 1,  0,  0,  0,  0,  0,  0 },  // 10
    /*  1 Tensta               */ { 1,  0,  0,  0,  0,  0,  0 },  // 10
    /*  2 Rinkeby              */ { 1,  0,  0,  0,  0,  0,  0 },  // 10
    /*  3 Rissne               */ { 1,  0,  0,  0,  0,  0,  0 },  // 10
    /*  4 Duvbo                */ { 1,  0,  0,  0,  0,  0,  0 },  // 10
    /*  5 Sundbybergs centrum  */ { 1,  0,  0,  0,  0,  0,  0 },  // 10
    /*  6 Solna strand         */ { 1,  0,  0,  0,  0,  0,  0 },  // 10
    /*  7 Huvudsta             */ { 1,  0,  0,  0,  0,  0,  0 },  // 10
    /*  8 Västra skogen        */ { 1,  1,  0,  0,  0,  0,  0 },  // 10, 11
    /*  9 Stadshagen           */ { 1,  1,  0,  0,  0,  0,  0 },  // 10, 11
    /* 10 Fridhemsplan         */ { 1,  1,  0,  0,  1,  1,  1 },  // 10, 11, 17, 18, 19
    /* 11 Rådhuset             */ { 1,  1,  0,  0,  0,  0,  0 },  // 10, 11
    /* 12 T-Centralen          */ { 1,  1,  1,  1,  1,  1,  1 },  // 10, 11, 13, 14, 17, 18, 19
    /* 13 Kungsträdgården      */ { 1,  1,  0,  0,  0,  0,  0 },  // 10, 11
    /* 14 Akalla               */ { 0,  1,  0,  0,  0,  0,  0 },  // 11
    /* 15 Husby                */ { 0,  1,  0,  0,  0,  0,  0 },  // 11
    /* 16 Kista                */ { 0,  1,  0,  0,  0,  0,  0 },  // 11
    /* 17 Hallonbergen         */ { 0,  1,  0,  0,  0,  0,  0 },  // 11
    /* 18 Näckrosen            */ { 0,  1,  0,  0,  0,  0,  0 },  // 11
    /* 19 Solna centrum        */ { 0,  1,  0,  0,  0,  0,  0 },  // 11
    /* 20 Ropsten              */ { 0,  0,  1,  0,  0,  0,  0 },  // 13
    /* 21 Gärdet               */ { 0,  0,  1,  0,  0,  0,  0 },  // 13
    /* 22 Karlaplan            */ { 0,  0,  1,  0,  0,  0,  0 },  // 13
    /* 23 Östermalmstorg       */ { 0,  0,  1,  1,  0,  0,  0 },  // 13, 14
    /* 24 Gamla stan           */ { 0,  0,  1,  1,  1,  1,  1 },  // 13, 14, 17, 18, 19
    /* 25 Slussen              */ { 0,  0,  1,  1,  1,  1,  1 },  // 13, 14, 17, 18, 19
    /* 26 Mariatorget          */ { 0,  0,  1,  1,  0,  0,  0 },  // 13, 14
    /* 27 Zinkensdamm          */ { 0,  0,  1,  1,  0,  0,  0 },  // 13, 14
    /* 28 Hornstull            */ { 0,  0,  1,  1,  0,  0,  0 },  // 13, 14
    /* 29 Liljeholmen          */ { 0,  0,  1,  1,  0,  0,  0 },  // 13, 14
    /* 30 Aspudden             */ { 0,  0,  1,  0,  0,  0,  0 },  // 13
    /* 31 Örnsberg             */ { 0,  0,  1,  0,  0,  0,  0 },  // 13
    /* 32 Axelsberg            */ { 0,  0,  1,  0,  0,  0,  0 },  // 13
    /* 33 Mälarhöjden          */ { 0,  0,  1,  0,  0,  0,  0 },  // 13
    /* 34 Bredäng              */ { 0,  0,  1,  0,  0,  0,  0 },  // 13
    /* 35 Sätra                */ { 0,  0,  1,  0,  0,  0,  0 },  // 13
    /* 36 Skärholmen           */ { 0,  0,  1,  0,  0,  0,  0 },  // 13
    /* 37 Vårberg              */ { 0,  0,  1,  0,  0,  0,  0 },  // 13
    /* 38 Vårby gård           */ { 0,  0,  1,  0,  0,  0,  0 },  // 13
    /* 39 Masmo                */ { 0,  0,  1,  0,  0,  0,  0 },  // 13
    /* 40 Fittja               */ { 0,  0,  1,  0,  0,  0,  0 },  // 13
    /* 41 Alby                 */ { 0,  0,  1,  0,  0,  0,  0 },  // 13
    /* 42 Hallunda             */ { 0,  0,  1,  0,  0,  0,  0 },  // 13
    /* 43 Norsborg             */ { 0,  0,  1,  0,  0,  0,  0 },  // 13
    /* 44 Mörby centrum        */ { 0,  0,  0,  1,  0,  0,  0 },  // 14
    /* 45 Danderyds sjukhus    */ { 0,  0,  0,  1,  0,  0,  0 },  // 14
    /* 46 Bergshamra           */ { 0,  0,  0,  1,  0,  0,  0 },  // 14
    /* 47 Universitetet        */ { 0,  0,  0,  1,  0,  0,  0 },  // 14
    /* 48 Tekniska högskolan   */ { 0,  0,  0,  1,  0,  0,  0 },  // 14
    /* 49 Stadion              */ { 0,  0,  0,  1,  0,  0,  0 },  // 14
    /* 50 Midsommarkransen     */ { 0,  0,  0,  1,  0,  0,  0 },  // 14
    /* 51 Telefonplan          */ { 0,  0,  0,  1,  0,  0,  0 },  // 14
    /* 52 Hägerstensåsen       */ { 0,  0,  0,  1,  0,  0,  0 },  // 14
    /* 53 Västertorp           */ { 0,  0,  0,  1,  0,  0,  0 },  // 14
    /* 54 Fruängen             */ { 0,  0,  0,  1,  0,  0,  0 },  // 14
    /* 55 Hässelby strand      */ { 0,  0,  0,  0,  1,  1,  1 },  // 17, 18, 19
    /* 56 Hässelby gård        */ { 0,  0,  0,  0,  1,  1,  1 },  // 17, 18, 19
    /* 57 Johannelund          */ { 0,  0,  0,  0,  1,  1,  1 },  // 17, 18, 19
    /* 58 Vällingby            */ { 0,  0,  0,  0,  1,  1,  1 },  // 17, 18, 19
    /* 59 Råcksta              */ { 0,  0,  0,  0,  1,  1,  1 },  // 17, 18, 19
    /* 60 Blackeberg           */ { 0,  0,  0,  0,  1,  1,  1 },  // 17, 18, 19
    /* 61 Islandstorget        */ { 0,  0,  0,  0,  1,  1,  1 },  // 17, 18, 19
    /* 62 Ängbyplan            */ { 0,  0,  0,  0,  1,  1,  1 },  // 17, 18, 19
    /* 63 Åkeshov              */ { 0,  0,  0,  0,  1,  1,  1 },  // 17, 18, 19
    /* 64 Brommaplan           */ { 0,  0,  0,  0,  1,  1,  1 },  // 17, 18, 19
    /* 65 Abrahamsberg         */ { 0,  0,  0,  0,  1,  1,  1 },  // 17, 18, 19
    /* 66 Stora mossen         */ { 0,  0,  0,  0,  1,  1,  1 },  // 17, 18, 19
    /* 67 Alvik                */ { 0,  0,  0,  0,  1,  1,  1 },  // 17, 18, 19
    /* 68 Kristineberg         */ { 0,  0,  0,  0,  1,  1,  1 },  // 17, 18, 19
    /* 69 Thorildsplan         */ { 0,  0,  0,  0,  1,  1,  1 },  // 17, 18, 19
    /* 70 S:t Eriksplan        */ { 0,  0,  0,  0,  1,  1,  1 },  // 17, 18, 19
    /* 71 Odenplan             */ { 0,  0,  0,  0,  1,  1,  1 },  // 17, 18, 19
    /* 72 Rådmansgatan         */ { 0,  0,  0,  0,  1,  1,  1 },  // 17, 18, 19
    /* 73 Hötorget             */ { 0,  0,  0,  0,  1,  1,  1 },  // 17, 18, 19
    /* 74 Medborgarplatsen     */ { 0,  0,  0,  0,  1,  1,  1 },  // 17, 18, 19
    /* 75 Skanstull            */ { 0,  0,  0,  0,  1,  1,  1 },  // 17, 18, 19
    /* 76 Gullmarsplan         */ { 0,  0,  0,  0,  1,  1,  1 },  // 17, 18, 19
    /* 77 Skärmarbrink         */ { 0,  0,  0,  0,  1,  1,  0 },  // 17, 18
    /* 78 Hammarbyhöjden       */ { 0,  0,  0,  0,  1,  0,  0 },  // 17
    /* 79 Björkhagen           */ { 0,  0,  0,  0,  1,  0,  0 },  // 17
    /* 80 Kärrtorp             */ { 0,  0,  0,  0,  1,  0,  0 },  // 17
    /* 81 Bagarmossen          */ { 0,  0,  0,  0,  1,  0,  0 },  // 17
    /* 82 Skarpnäck            */ { 0,  0,  0,  0,  1,  0,  0 },  // 17
    /* 83 Blåsut               */ { 0,  0,  0,  0,  0,  1,  0 },  // 18
    /* 84 Sandsborg            */ { 0,  0,  0,  0,  0,  1,  0 },  // 18
    /* 85 Skogskyrkogården     */ { 0,  0,  0,  0,  0,  1,  0 },  // 18
    /* 86 Tallkrogen           */ { 0,  0,  0,  0,  0,  1,  0 },  // 18
    /* 87 Gubbängen            */ { 0,  0,  0,  0,  0,  1,  0 },  // 18
    /* 88 Hökarängen           */ { 0,  0,  0,  0,  0,  1,  0 },  // 18
    /* 89 Farsta               */ { 0,  0,  0,  0,  0,  1,  0 },  // 18
    /* 90 Farsta strand        */ { 0,  0,  0,  0,  0,  1,  0 },  // 18
    /* 91 Globen               */ { 0,  0,  0,  0,  0,  0,  1 },  // 19
    /* 92 Enskede gård         */ { 0,  0,  0,  0,  0,  0,  1 },  // 19
    /* 93 Sockenplan           */ { 0,  0,  0,  0,  0,  0,  1 },  // 19
    /* 94 Svedmyra             */ { 0,  0,  0,  0,  0,  0,  1 },  // 19
    /* 95 Stureby              */ { 0,  0,  0,  0,  0,  0,  1 },  // 19
    /* 96 Bandhagen            */ { 0,  0,  0,  0,  0,  0,  1 },  // 19
    /* 97 Högdalen             */ { 0,  0,  0,  0,  0,  0,  1 },  // 19
    /* 98 Rågsved              */ { 0,  0,  0,  0,  0,  0,  1 },  // 19
    /* 99 Hagsätra             */ { 0,  0,  0,  0,  0,  0,  1 },  // 19
};
