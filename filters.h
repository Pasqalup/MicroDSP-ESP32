#pragma once

#ifndef FILTERS_H
#define FILTERS_H

typedef struct {
  float b0, b1, b2; // feedforward coefficients
  float a1, a2;     // feedback coefficients
  float s1, s2;     // state variables
} BiquadFilter;




inline float processBiquad(BiquadFilter& f, float x) {
    float y = f.b0 * x + f.s1;

    f.s1 = f.b1 * x - f.a1 * y + f.s2;
    f.s2 = f.b2 * x - f.a2 * y;

    return y;
}


// python script will generate the following code and insert it between the markers below
inline BiquadFilter filtersL[] = {
//{{FILTERS L BEGIN}}
    {1.00031775f, -1.99598012f, 0.995670291f, -1.99598113f, 0.995987033f, 0.0f, 0.0f},
    {1.00043131f, -1.99642349f, 0.996218403f, -1.99642349f, 0.996649713f, 0.0f, 0.0f},
    {0.996878831f, -1.97940179f, 0.982864953f, -1.97940179f, 0.979743784f, 0.0f, 0.0f},
    {0.988234673f, -1.91732839f, 0.930514426f, -1.91732839f, 0.9187491f, 0.0f, 0.0f},
    {1.06076622f, -1.87661079f, 0.826921325f, -1.87661079f, 0.887687549f, 0.0f, 0.0f},
    {1.0151668f, -1.67733747f, 0.760157857f, -1.67733747f, 0.775324658f, 0.0f, 0.0f},
    {1.13331478f, -1.37260296f, 0.634395204f, -1.37260296f, 0.767709984f, 0.0f, 0.0f},
    {1.15566084f, -0.456699308f, 0.485002865f, -0.456699308f, 0.640663701f, 0.0f, 0.0f},
    {1.12949479f, 0.332805172f, 0.178097412f, 0.332805172f, 0.307592202f, 0.0f, 0.0f},
    {1.0491051f, 0.742504187f, 0.576284971f, 0.805613821f, 0.562280436f, 0.0f, 0.0f},
//{{FILTERS L END}}
};
inline BiquadFilter filtersR[] = {
//{{FILTERS R BEGIN}}
    {1.00031775f, -1.99598012f, 0.995670291f, -1.99598113f, 0.995987033f, 0.0f, 0.0f},
    {1.00043131f, -1.99642349f, 0.996218403f, -1.99642349f, 0.996649713f, 0.0f, 0.0f},
    {0.996878831f, -1.97940179f, 0.982864953f, -1.97940179f, 0.979743784f, 0.0f, 0.0f},
    {0.988234673f, -1.91732839f, 0.930514426f, -1.91732839f, 0.9187491f, 0.0f, 0.0f},
    {1.06076622f, -1.87661079f, 0.826921325f, -1.87661079f, 0.887687549f, 0.0f, 0.0f},
    {1.0151668f, -1.67733747f, 0.760157857f, -1.67733747f, 0.775324658f, 0.0f, 0.0f},
    {1.13331478f, -1.37260296f, 0.634395204f, -1.37260296f, 0.767709984f, 0.0f, 0.0f},
    {1.15566084f, -0.456699308f, 0.485002865f, -0.456699308f, 0.640663701f, 0.0f, 0.0f},
    {1.12949479f, 0.332805172f, 0.178097412f, 0.332805172f, 0.307592202f, 0.0f, 0.0f},
    {1.0491051f, 0.742504187f, 0.576284971f, 0.805613821f, 0.562280436f, 0.0f, 0.0f},
//{{FILTERS R END}}
};

inline float pregain = 
//{{PREGAIN GOES HERE}}
    0.375837404f

// MAKE VERY SURE EMPTY SPACE ABOVE THIS LINE AND SEMICOLON BELOW
;



//end python generated code
#endif // FILTERS_H