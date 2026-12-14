//go:build ignore

// The quad's textures (test/js/web/quad, doc/js/SPEC.md §16.2, JS7.2), Arbace's own: run from this directory with TamaGo's go,
// `go run gen.go checker.png photo.jpg`, it writes them byte for byte (Go's image/png at BestCompression, image/jpeg at
// quality 100). checker.png: 2x2 NRGBA, red, green, blue, yellow at alpha 128; photo.jpg: 16x8, its left half red, its
// right blue.

package main

import (
	"image"
	"image/color"
	"image/jpeg"
	"image/png"
	"os"
)

func main() {
	p := image.NewNRGBA(image.Rect(0, 0, 2, 2))
	p.SetNRGBA(0, 0, color.NRGBA{255, 0, 0, 255})
	p.SetNRGBA(1, 0, color.NRGBA{0, 255, 0, 255})
	p.SetNRGBA(0, 1, color.NRGBA{0, 0, 255, 255})
	p.SetNRGBA(1, 1, color.NRGBA{255, 255, 0, 128})
	f, _ := os.Create(os.Args[1])
	(&png.Encoder{CompressionLevel: png.BestCompression}).Encode(f, p)
	f.Close()
	j := image.NewRGBA(image.Rect(0, 0, 16, 8))
	for y := 0; y < 8; y++ {
		for x := 0; x < 16; x++ {
			c := color.RGBA{255, 0, 0, 255}
			if x >= 8 {
				c = color.RGBA{0, 0, 255, 255}
			}
			j.SetRGBA(x, y, c)
		}
	}
	g, _ := os.Create(os.Args[2])
	jpeg.Encode(g, j, &jpeg.Options{Quality: 100})
	g.Close()
}
