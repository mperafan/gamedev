#version 330

in vec2 fragTexCoord;

uniform sampler2D texture0;
uniform vec4 solidColor;

out vec4 finalColor;

void main()
{
    vec4 texel = texture(texture0, fragTexCoord);

    // ⭐ umbral de alpha (clave)
    if (texel.a < 0.01)
        discard;

    // ⭐ color sólido uniforme
    finalColor = solidColor;
}