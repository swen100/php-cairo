--TEST--
Cairo\Pattern\RasterSource argument and callback errors
--EXTENSIONS--
eos_datastructures
--SKIPIF--
<?php
include __DIR__ . '/../../skipif.inc';
?>
--FILE--
<?php
class NotASurface extends Cairo\Pattern\RasterSource {
    public function acquire(Cairo\Surface $target, Cairo\Rectangle $extents) {
        return 'nope';
    }
}

try {
    new Cairo\Pattern\RasterSource(Cairo\Surface\Content::COLOR, 1, 1);
} catch (Error $e) {
    echo $e->getMessage(), PHP_EOL;
}

try {
    new NotASurface(99, 1, 1);
} catch (TypeError $e) {
    echo $e->getMessage(), PHP_EOL;
}

try {
    new NotASurface(Cairo\Surface\Content::COLOR, -1, 1);
} catch (ValueError $e) {
    echo $e->getMessage(), PHP_EOL;
}

$pattern = new NotASurface(Cairo\Surface\Content::COLOR, 4, 4);
try {
    $pattern->__construct(Cairo\Surface\Content::COLOR, 4, 4);
} catch (Cairo\Exception $e) {
    echo $e->getMessage(), PHP_EOL;
}

/* the TypeError from inside the callback must reach the caller of paint() */
$context = new Cairo\Context(new Cairo\Surface\Image(Cairo\Surface\ImageFormat::ARGB32, 4, 4));
$context->setPattern($pattern);
try {
    $context->paint();
    echo "no exception\n";
} catch (Throwable $e) {
    for (; $e; $e = $e->getPrevious()) {
        if ($e instanceof TypeError) {
            echo $e->getMessage(), PHP_EOL;
        }
    }
}
?>
--EXPECT--
Cannot instantiate abstract class Cairo\Pattern\RasterSource
Value 99 provided is not a const in enum Cairo\Surface\Content
Cairo\Pattern\RasterSource::__construct(): Argument #2 ($width) must be between 0 and 2147483647
Cairo\Pattern\RasterSource is already constructed
Cairo\Pattern\RasterSource::acquire() must return a Cairo\Surface
