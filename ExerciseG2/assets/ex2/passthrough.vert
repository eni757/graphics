#version 430

//input data
layout( location = 0 ) in vec2 iPosition;
layout( location = 1 ) in vec3 iColor;

//output data
out vec3 v2fColor;

void main()
{
    //copy input colour to output colour atrribute
    v2fColor = iColor;

    //copy position to built in gl_Position

    gl_Position = vec4( iPosition.xy, 0.0, 1.0 );

}
