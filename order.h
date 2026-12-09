
#define MAX_STATION_NAME 32

const char station_lookup[][MAX_STATION_NAME] = {

    // LINE 10: indices 0-13
    "Hjulsta",                  // 0
    "Tensta",                   // 1
    "Rinkeby",                  // 2
    "Rissne",                   // 3
    "Duvbo",                    // 4
    "Sundbybergs centrum",      // 5
    "Solna strand",             // 6
    "Huvudsta",                 // 7
    "Västra skogen",            // 8
    "Stadshagen",               // 9
    "Fridhemsplan",             // 10
    "Rådhuset",                 // 11
    "T-Centralen",              // 12
    "Kungsträdgården",          // 13

    // LINE 11: indices 14-25
    "Akalla",                   // 14
    "Husby",                    // 15
    "Kista",                    // 16
    "Hallonbergen",             // 17
    "Näckrosen",                // 18
    "Solna centrum",            // 19
    "Västra skogen",            // 20 (repeat: 8)
    "Stadshagen",               // 21 (repeat: 9)
    "Fridhemsplan",             // 22 (repeat: 10)
    "Rådhuset",                 // 23 (repeat: 11)
    "T-Centralen",              // 24 (repeat: 12)
    "Kungsträdgården",          // 25 (repeat: 13)

    // LINE 13: indices 26-50
    "Ropsten",                  // 26
    "Gärdet",                   // 27
    "Karlaplan",                // 28
    "Östermalmstorg",            // 29
    "T-Centralen",              // 30 (repeat: 12)
    "Gamla stan",               // 31
    "Slussen",                  // 32
    "Mariatorget",              // 33
    "Zinkensdamm",              // 34
    "Hornstull",                // 35
    "Liljeholmen",               // 36
    "Aspudden",                 // 37
    "Örnsberg",                 // 38
    "Axelsberg",                // 39
    "Mälarhöjden",              // 40
    "Bredäng",                  // 41
    "Sätra",                    // 42
    "Skärholmen",               // 43
    "Vårberg",                  // 44
    "Vårby gård",               // 45
    "Masmo",                    // 46
    "Fittja",                   // 47
    "Alby",                     // 48
    "Hallunda",                 // 49
    "Norsborg",                 // 50

    // LINE 14: indices 51-69
    "Mörby centrum",            // 51
    "Danderyds sjukhus",        // 52
    "Bergshamra",                // 53
    "Universitetet",            // 54
    "Tekniska högskolan",       // 55
    "Stadion",                  // 56
    "Östermalmstorg",            // 57 (repeat: 29)
    "T-Centralen",              // 58 (repeat: 12)
    "Gamla stan",               // 59 (repeat: 31)
    "Slussen",                  // 60 (repeat: 32)
    "Mariatorget",              // 61 (repeat: 33)
    "Zinkensdamm",              // 62 (repeat: 34)
    "Hornstull",                // 63 (repeat: 35)
    "Liljeholmen",               // 64 (repeat: 36)
    "Midsommarkransen",         // 65
    "Telefonplan",              // 66
    "Hägerstensåsen",           // 67
    "Västertorp",               // 68
    "Fruängen",                 // 69

    // LINE 17: indices 70-101
    "Hässelby strand",          // 70
    "Hässelby gård",            // 71
    "Johannelund",              // 72
    "Vällingby",                // 73
    "Råcksta",                  // 74
    "Blackeberg",               // 75
    "Islandstorget",            // 76
    "Ängbyplan",                // 77
    "Åkeshov",                  // 78
    "Brommaplan",               // 79
    "Abrahamsberg",             // 80
    "Stora mossen",             // 81
    "Alvik",                    // 82
    "Kristineberg",             // 83
    "Thorildsplan",             // 84
    "Fridhemsplan",             // 85 (repeat: 10)
    "S:t Eriksplan",            // 86
    "Odenplan",                 // 87
    "Rådmansgatan",             // 88
    "Hötorget",                 // 89
    "T-Centralen",              // 90 (repeat: 12)
    "Gamla stan",               // 91 (repeat: 31)
    "Slussen",                  // 92 (repeat: 32)
    "Medborgarplatsen",         // 93
    "Skanstull",                // 94
    "Gullmarsplan",             // 95
    "Skärmarbrink",             // 96
    "Hammarbyhöjden",           // 97
    "Björkhagen",               // 98
    "Kärrtorp",                 // 99
    "Bagarmossen",              // 100
    "Skarpnäck" ,               // 101

    // LINE 18: indices 102-136
    "Hässelby strand",          // 102 (repeat: 70)
    "Hässelby gård",            // 103 (repeat: 71)
    "Johannelund",              // 104 (repeat: 72)
    "Vällingby",                // 105 (repeat: 73)
    "Råcksta",                  // 106 (repeat: 74)
    "Blackeberg",               // 107 (repeat: 75)
    "Islandstorget",            // 108 (repeat: 76)
    "Ängbyplan",                // 109 (repeat: 77)
    "Åkeshov",                  // 110 (repeat: 78)
    "Brommaplan",               // 111 (repeat: 79)
    "Abrahamsberg",             // 112 (repeat: 80)
    "Stora mossen",             // 113 (repeat: 81)
    "Alvik",                    // 114 (repeat: 82)
    "Kristineberg",             // 115 (repeat: 83)
    "Thorildsplan",             // 116 (repeat: 84)
    "Fridhemsplan",             // 117 (repeat: 10)
    "S:t Eriksplan",            // 118 (repeat: 86)
    "Odenplan",                 // 119 (repeat: 87)
    "Rådmansgatan",             // 120 (repeat: 88)
    "Hötorget",                 // 121 (repeat: 89)
    "T-Centralen",              // 122 (repeat: 12)
    "Gamla stan",               // 123 (repeat: 31)
    "Slussen",                  // 124 (repeat: 32)
    "Medborgarplatsen",         // 125 (repeat: 93)
    "Skanstull",                // 126 (repeat: 94)
    "Gullmarsplan",             // 127 (repeat: 95)
    "Skärmarbrink",             // 128 (repeat: 96)
    "Blåsut",                   // 129
    "Sandsborg",                // 130
    "Skogskyrkogården",         // 131
    "Tallkrogen",               // 132
    "Gubbängen",                // 133
    "Hökarängen",               // 134
    "Farsta",                   // 135
    "Farsta strand",            // 136

    // LINE 19: indices 137-171
    "Hässelby strand",          // 137 (repeat: 70)
    "Hässelby gård",            // 138 (repeat: 71)
    "Johannelund",              // 139 (repeat: 72)
    "Vällingby",                // 140 (repeat: 73)
    "Råcksta",                  // 141 (repeat: 74)
    "Blackeberg",               // 142 (repeat: 75)
    "Islandstorget",            // 143 (repeat: 76)
    "Ängbyplan",                // 144 (repeat: 77)
    "Åkeshov",                  // 145 (repeat: 78)
    "Brommaplan",               // 146 (repeat: 79)
    "Abrahamsberg",             // 147 (repeat: 80)
    "Stora mossen",             // 148 (repeat: 81)
    "Alvik",                    // 149 (repeat: 82)
    "Kristineberg",             // 150 (repeat: 83)
    "Thorildsplan",             // 151 (repeat: 84)
    "Fridhemsplan",             // 152 (repeat: 10)
    "S:t Eriksplan",            // 153 (repeat: 86)
    "Odenplan",                 // 154 (repeat: 87)
    "Rådmansgatan",             // 155 (repeat: 88)
    "Hötorget",                 // 156 (repeat: 89)
    "T-Centralen",              // 157 (repeat: 12)
    "Gamla stan",               // 158 (repeat: 31)
    "Slussen",                  // 159 (repeat: 32)
    "Medborgarplatsen",         // 160 (repeat: 93)
    "Skanstull",                // 161 (repeat: 94)
    "Gullmarsplan",             // 162 (repeat: 95)
    "Globen",                   // 163
    "Enskede gård",             // 164
    "Sockenplan",               // 165
    "Svedmyra",                 // 166
    "Stureby",                  // 167
    "Bandhagen",                // 168
    "Högdalen",                 // 169
    "Rågsved",                  // 170
    "Hagsätra"                  // 171
};
