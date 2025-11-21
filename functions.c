

//1.A
#include <stdint.h>

#define IMG_W 128
#define IMG_H 128

#define HIST_SIZE 256

void compute_histogram(const uint8_t *img, uint32_t *hist)
{
    for (int i = 0; i < HIST_SIZE; i++)
        hist[i] = 0;

    uint32_t total = IMG_W * IMG_H;

    for (uint32_t i = 0; i < total; i++)
    {
        uint8_t px = img[i];    
        hist[px]++;             
    }
}

// 2.B
#include <stdint.h>

#define HIST_SIZE 256

void hist_eq_u8(
    const uint8_t *in,
    uint8_t *out,
    uint32_t w,
    uint32_t h)
{
    uint32_t hist[HIST_SIZE] = {0};
    uint32_t cdf[HIST_SIZE] = {0};
    uint8_t  lut[HIST_SIZE];

    uint32_t total = w * h;

    for (uint32_t i = 0; i < total; i++)
    {
        hist[in[i]]++;
    }

    cdf[0] = hist[0];
    for (int i = 1; i < HIST_SIZE; i++)
    {
        cdf[i] = cdf[i - 1] + hist[i];
    }

    uint32_t cdf_min = 0;
    for (int i = 0; i < HIST_SIZE; i++)
    {
        if (cdf[i] != 0)
        {
            cdf_min = cdf[i];
            break;
        }
    }

    uint32_t denom = total - cdf_min;
    if (denom == 0) denom = 1; 


    for (int i = 0; i < HIST_SIZE; i++)
    {
        uint32_t num = (cdf[i] - cdf_min) * 255;
        lut[i] = (uint8_t)(num / denom);
    }

    for (uint32_t i = 0; i < total; i++)
    {
        out[i] = lut[in[i]];
    }
}


// 3.A
void conv2d(
    const uint8_t *in,
    uint8_t *out,
    int w, int h,
    const int *k, int ks, int div)
{
    int r = ks / 2;

    for (int y = 0; y < h; y++)
    {
        for (int x = 0; x < w; x++)
        {
            int sum = 0;

            for (int ky = -r; ky <= r; ky++)
            for (int kx = -r; kx <= r; kx++)
            {
                int iy = y + ky;
                int ix = x + kx;

                if (iy >= 0 && iy < h && ix >= 0 && ix < w)
                    sum += in[iy*w + ix] *
                           k[(ky+r)*ks + (kx+r)];
            }

            if (div) sum /= div;
            if (sum < 0) sum = 0;
            if (sum > 255) sum = 255;

            out[y*w + x] = (uint8_t)sum;
        }
    }
}

// 4.A
#include <stdint.h>

static void sort9(uint8_t *v)
{
    for(int i=0;i<9;i++)
        for(int j=i+1;j<9;j++)
            if(v[j] < v[i]) { uint8_t t=v[i]; v[i]=v[j]; v[j]=t; }
}

void median3x3(
    const uint8_t *in,
    uint8_t *out,
    int w, int h)
{
    for(int y=0;y<h;y++)
    for(int x=0;x<w;x++)
    {
        uint8_t win[9];
        int n=0;

        for(int ky=-1;ky<=1;ky++)
        for(int kx=-1;kx<=1;kx++)
        {
            int iy=y+ky, ix=x+kx;
            win[n++] = (iy>=0 && iy<h && ix>=0 && ix<w) ? in[iy*w+ix] : 0;
        }

        sort9(win);
        out[y*w + x] = win[4];   // median
    }
}