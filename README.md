## OpenGL experiment where I tried to make a soft outline effect.

it worked, but it didn't look the way it wanted.
also, this is very much me being new to C++, so the code is
not exactly something I'm super proud of, and I used some
codegen to create the headers to copy past GLSL into a const
string during compile.

this means you do have to run ``make build`` once to prevent errors
from showing up in the shaderlist code

also, I made an active effort to not resort to OOP, but getting the
habit of OOP, or specifically:

>    compile time hierarchy of encapsulation that matches the 
>    domain model 

*(Verbatim Casey Muratori's definition in the presentation he gave titled The Big OOPs: Anatomy of a Thirty-five-year Mistake)* 

Unlearning the habit of OOP'ing everything has been not easy.
