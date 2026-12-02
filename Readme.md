# org.ietr.preesm.JPEG2000 project
## Project description
This project implements a JPEG2000 image compression algorithm using PREESM. It contains:
* A PREESM workflow with application flattening, mapping and code generation.
* Four applications named `top_JPEG2000_<N>L_<padding>` (see Available main graphs).
* Several PC architecture models supporting configurations from 1 to 12 cores.
* The associated code, headers with function prototypes and CMakeLists to execute the code.

## JPEG2000 Principle
JPEG2000 uses the **Discrete Wavelet Transform (DWT)** to decompose an image into different frequency sub-bands.

the process involves three main steps : 
- Wavelet Transform, 
- Quantization,
- Encoding.

### Wavelet Transform
The wavelet transform separates image information into low-frequency and high-frequency components using high-pass and low-pass filters.

The transformation is applied in both horizontal and vertical directions, producing four sub-bands:
- **LL**: low-frequency information in both directions. It represents a low-resolution approximation of the image.
- **LH**: low-frequency horizontal and high-frequency vertical information.
- **HL**: high-frequency horizontal and low-frequency vertical information.
- **HH**: high-frequency information in both directions.

If we want a multilevel decomposition, the LL sub-band is decomposed again into four new sub-bands.

### Quantization
After the wavelet transform, the image is represented by wavelet coefficients distributed across the different sub-bands.

Each coefficient is divided by a quantization step and rounded to an integer:
$q = \operatorname{round}\left(\frac{c}{\Delta}\right)$  

Where:
- `c` is the original wavelet coefficient.
- `Δ` is the quantization step.
- `q` is the quantized coefficient.

Note : quantization is a lossy operation.

### Encoding
After quantization, the resulting coefficients are encoded into a compressed bitstream. JPEG2000 uses arithmetic coding (EBCOT) to efficiently represent the quantized coefficients while minimizing the number of bits required for storage or transmission.

## Implementation
The implementation follows the main JPEG2000 processing steps, up to quantization. The encoding stage is currently not implemented.

### Wavelet Filter
Two wavelet filters are available:
- **Daubechies** (default).
- **LeGall**.

To change the filter, modify `#define DAUBECHIES 1` in `WT_function.c` (`1` for Daubechies, `0` for LeGall).

### Parameters
The main algorithm parameters are:
- `QParam`: Quantization parameter, controlling the quantization step `Δ` (0 means no quantization).
- `Level`: Number of wavelet decomposition levels.

At the end of the video a PSNR is calculated and printed in the terminal.
The PSNR (Peak Signal-to-Noise Ratio) is calculated and printed in the terminal at the same time as the fps.

## Guide
To launch PREESM on this tutorial:

* Import the org.ietr.preesm.jpeg2000 project into your Workspace
* Right-click on the workflow. Choose on of the scenarios
* Wait for the end of the mapping
* Use CMakeLists to generate your C project
* Launch the execution

## Available main graphs
The different `.pi` files correspond to different configurations of the JPEG2000 application.

| File                               | Decomposition Levels | Padding strategy   | Description                                                           |
| ---------------------------------- | -------------------- | ------------------ | --------------------------------------------------------------------- |
| `top_JPEG2000_1L_noPadding.pi`     | 1                    | None               | JPEG2000 with one decomposition level and no padding.                 |
| `top_JPEG2000_3L_paddingActor.pi`  | 3                    | Dedicated actor    | Padding is performed by a dedicated actor in the graph.               |
| `top_JPEG2000_3L_paddingInRead.pi` | 3                    | Integrated in Read | Padding is performed directly in the yuvRead function.                |
| `top_JPEG2000_6L_paddingActor.pi`  | 6                    | Dedicated actor    | JPEG2000 with six decomposition levels and a dedicated padding actor. |

## Experimental Results
This section presents the experimental results obtained with the different graph configurations.
### Akiyo.yuv (352x288)

|      Q       | PSNR 1 level (dB) | PSNR 3 levels (dB) | PSNR 6 levels (dB) |
| :----------: | :---------------: | :----------------: | :----------------: |
| None (Q = 0) |    145.401062     |     140.303955     |     137.335632     |
|    Q = 10    |     47.831287     |     49.436790      |     49.377407      |
|    Q = 20    |     43.738304     |     46.496506      |     46.278404      |
|    Q = 30    |     40.983128     |     44.694714      |     44.491589      |
|    Q = 60    |     35.881962     |     41.189095      |     40.610718      |

**Performance:**

| Configuration | FPS  |
| ------------- | ---- |
| 1 level       | 70   |
| 3 levels      | 51.4 |

### ShakeNDry.yuv (1920x1080):

|      Q       | PSNR 1 level (dB) | PSNR 3 levels (dB) | PSNR 6 levels (dB) |
| :----------: | :---------------: | :----------------: | :----------------: |
| None (Q = 0) |    145.978058     |     140.889633     |     137.581879     |
|    Q = 60    |     37.131962     |     47.710228      |     47.669422      |
