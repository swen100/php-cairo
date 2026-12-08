--TEST--
Cairo\Pattern\RasterSource copies held by a recording surface
--EXTENSIONS--
eos_datastructures
--SKIPIF--
<?php
include __DIR__ . '/../../skipif.inc';
?>
--FILE--
<?php
class Counting extends Cairo\Pattern\RasterSource {
    public static $calls = [];

    public function acquire(Cairo\Surface $target, Cairo\Rectangle $extents): Cairo\Surface {
        self::$calls[] = 'acquire';
        return new Cairo\Surface\Image(Cairo\Surface\ImageFormat::ARGB32, 4, 4);
    }
    public function snapshot(): void { self::$calls[] = 'snapshot'; }
    public function copy(): void { self::$calls[] = 'copy'; }
    public function finish(): void { self::$calls[] = 'finish'; }
}

function record(Cairo\Pattern $pattern): Cairo\Surface\Recording {
    $recording = new Cairo\Surface\Recording(Cairo\Surface\Content::COLOR_ALPHA);
    $context = new Cairo\Context($recording);
    $context->setPattern($pattern);
    $context->paint();
    return $recording;
}

function replay(Cairo\Surface $recording): void {
    $context = new Cairo\Context(new Cairo\Surface\Image(Cairo\Surface\ImageFormat::ARGB32, 4, 4));
    $context->setSurface($recording);
    $context->paint();
}

/* recording keeps a snapshot copy of the pattern */
$pattern = new Counting(Cairo\Surface\Content::COLOR_ALPHA, 4, 4);
$recording = record($pattern);
var_dump(in_array('copy', Counting::$calls), in_array('snapshot', Counting::$calls));

/* replaying it asks the live object for pixels */
Counting::$calls = [];
replay($recording);
var_dump(in_array('acquire', Counting::$calls));

/* dropping the recording drops the copy */
Counting::$calls = [];
unset($recording);
var_dump(in_array('finish', Counting::$calls));

/* the copy outlives the object: replaying must not call into a freed object */
$recording = record($pattern);
unset($pattern);
Counting::$calls = [];
try {
    replay($recording);
} catch (Cairo\Exception $e) {
}
var_dump(Counting::$calls);
unset($recording);
echo "survived\n";
?>
--EXPECT--
bool(true)
bool(true)
bool(true)
bool(true)
array(0) {
}
survived
