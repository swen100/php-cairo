--TEST--
Cairo\Context frees its surface when the context goes
--EXTENSIONS--
eos_datastructures
--SKIPIF--
<?php
include __DIR__ . '/../skipif.inc';
?>
--FILE--
<?php
class Probe extends Cairo\Surface\Image {
    public function __destruct() { echo "surface freed\n"; }
}

/* the context holds the only reference, so dropping it must free the surface */
$context = new Cairo\Context(new Probe(Cairo\Surface\ImageFormat::ARGB32, 10, 10));
unset($context);
echo "context gone\n";
?>
--EXPECT--
surface freed
context gone
