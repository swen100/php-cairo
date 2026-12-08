--TEST--
Cairo\Surface->createForRectangle() keeps its parent alive
--EXTENSIONS--
eos_datastructures
--SKIPIF--
<?php
include __DIR__ . '/../skipif.inc';
?>
--FILE--
<?php
/* the sub surface has to outlive the function it was made in */
function makeSub(): Cairo\Surface {
    $parent = new Cairo\Surface\Image(Cairo\Surface\ImageFormat::ARGB32, 40, 40);
    return $parent->createForRectangle(0, 0, 10, 10);
}

$sub = makeSub();
/* churn the VM stack the parent zval used to point into */
$junk = [];
for ($i = 0; $i < 500; $i++) { $junk[] = str_repeat('q', 128); }

$context = new Cairo\Context($sub);
$context->rectangle(0, 0, 5, 5);
$context->fill();
unset($context, $sub);
echo 'still alive', PHP_EOL;
?>
--EXPECTF--
still alive
