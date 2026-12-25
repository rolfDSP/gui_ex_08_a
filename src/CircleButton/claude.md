Claude,

in this sub folder create a C++ class named CircleButton 
with the corresponding source and header file.

Inside this class create a custom control element for
the wxWidget GUI framework which has the following 
properties and functions:

A round shaped push button, which has a 3D like look and feel.
The button should have an adjustable color, which can be
set with the
setColor(color) 
function.

It should have an adjustable size depending on the size 
height and width ratio the button should be round or
an ellipse.

setSize(size)

The button should have a text label, which is always displayed.
The text should have "Button" as default text and the

setText(text)

function is to set the text.
The text size should be adapted so it fits in one line.

With
setTextColor(color)

the user should set the text color. default is black.

When the user clicks on the button (left mouse click) and 
holds the button down the control should get into another
state and like on a rectangular standard button, the knob
should look like being pressed.

There are 2 states of the button:
RELEASED
CLICKED

There should be events, where a user can derive a custom
class from when
- The button is pressed:

onButtonClicked()

and released:

on ButtonReleased()

