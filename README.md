# Image-processor

Simple console utility for concurrent image editing

<img src="./example.gif" alt="example.gif">

# Usage

```imgp [-h] [-v] [-s] [-i inputPath] [-o outputPath] [-f filterType] [-t threadCount] [-k chunkHeight]```

- ```h``` prints help sheet
- ```v``` verbose mode; default: off
- ```s``` sleep mode (simulated processing time); default: off
- ```inputPath``` path to the input file
- ```outputPath``` path to the output file; default: ```./output.bmp``` (supports only ```.bmp``` output)
- ```filterType``` one of the following filters: ```grayscale```, ```invert```, ```red```, ```green```, ```blue```, ```distort```; default: ```invert```
- ```threadCount``` number of workers (consumers); default: hardware concurrency capacity
- ```chunkHeight``` vertical size of a single chunk (task); default: 64