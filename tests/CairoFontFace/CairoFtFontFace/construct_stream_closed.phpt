--TEST--
new Cairo\FontFace\Ft survives the caller closing the stream
--EXTENSIONS--
eos_datastructures
--SKIPIF--
<?php
include __DIR__ . '/../../skipif.inc';
?>
--FILE--
<?php
function drawAbc(bool $closeEarly): int {
    $fp = fopen(__DIR__ . '/Vera.ttf', 'rb');
    $face = new Cairo\FontFace\Ft($fp);

    /* the font has to be readable even when the caller drops its handle at once */
    if ($closeEarly) {
        fclose($fp);
    }

    $surface = new Cairo\Surface\Image(Cairo\Surface\ImageFormat::ARGB32, 60, 30);
    $context = new Cairo\Context($surface);
    $context->setFontFace($face);
    $context->setFontSize(14);
    $context->moveTo(2, 20);
    $context->showText('abc');

    return 60 * 30 * 4 - substr_count($surface->getData(), "\x00");
}

$open   = drawAbc(false);
$closed = drawAbc(true);

var_dump($open > 0);
var_dump($open === $closed);
?>
--EXPECT--
bool(true)
bool(true)
