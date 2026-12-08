--TEST--
Cairo\Pattern\RasterSource draws what acquire() returns
--EXTENSIONS--
eos_datastructures
--SKIPIF--
<?php
include __DIR__ . '/../../skipif.inc';
?>
--FILE--
<?php
class Red extends Cairo\Pattern\RasterSource {
    public $log = [];

    public function acquire(Cairo\Surface $target, Cairo\Rectangle $extents): Cairo\Surface {
        $this->log[] = 'acquire';
        $image = new Cairo\Surface\Image(Cairo\Surface\ImageFormat::ARGB32, 10, 10);
        $context = new Cairo\Context($image);
        $context->setSourceRGB(1, 0, 0);
        $context->paint();
        /* nothing in PHP keeps $image after this: the extension has to */
        return $image;
    }

    public function release(Cairo\Surface $surface): void {
        $this->log[] = 'release';
    }
}

$pattern = new Red(Cairo\Surface\Content::COLOR_ALPHA, 10, 10);

$surface = new Cairo\Surface\Image(Cairo\Surface\ImageFormat::ARGB32, 20, 20);
$context = new Cairo\Context($surface);
$context->setPattern($pattern);
$context->paint();
echo implode(' ', array_unique($pattern->log)), PHP_EOL;

$surface->flush();
$data = $surface->getData();
$stride = $surface->getStride();
/* ARGB32 is stored B, G, R, A on little endian machines */
echo bin2hex(substr($data, 0, 4)), PHP_EOL;
/* outside the 10x10 source */
echo bin2hex(substr($data, 15 * $stride + 15 * 4, 4)), PHP_EOL;
?>
--EXPECT--
acquire release
0000ffff
00000000
