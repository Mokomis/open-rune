
#include "Precomp.h"
#include "FileResource.h"
#include "Render/ShadowSettings.h"
#include "sgsr/SGSRShader.h"
#include "cas/CASShader.h"

// I probably should find a less brain dead way of doing this. :)

std::string FileResource::readAllText(const std::string& filename)
{
	if (filename == "shaders/Scene.vert")
	{
		return R"(
			layout(constant_id=1002) const bool OpenRuneFixedPbr=false;
            layout(push_constant) uniform ScenePushConstants
			{
				mat4 objectToProjection;
				mat4 objectToView;
				vec4 nearClip;
				uint uHitIndex;
				uint padding1, padding2, padding3;
			};

			layout(location = 0) in uint aFlags;
			layout(location = 1) in vec3 aPosition;
			layout(location = 2) in vec2 aTexCoord;
			layout(location = 3) in vec2 aTexCoord2;
			layout(location = 4) in vec2 aTexCoord3;
			layout(location = 5) in vec2 aTexCoord4;
			layout(location = 6) in vec4 aColor;
			layout(location = 7) in ivec4 aTextureBinds;
            layout(location = 8) in vec3 aNormal;

			layout(location = 0) flat out uint flags;
			layout(location = 1) out vec2 texCoord;
			layout(location = 2) out vec2 texCoord2;
			layout(location = 3) out vec2 texCoord3;
			layout(location = 4) out vec2 texCoord4;
			layout(location = 5) out vec4 color;
			#ifndef NO_HIT_OUTPUT
			layout(location = 6) flat out uint hitIndex;
			#endif
			layout(location = 7) flat out ivec4 textureBinds;
            layout(location = 8) out vec3 reliefViewPosition;
            layout(location = 9) out vec3 meshPosition;
            layout(location = 10) out vec3 meshNormal;
            layout(location = 11) out vec3 environmentDiffuse;
            layout(location = 12) out vec3 environmentSpecular;
            #ifdef CREST_WATER
            layout(location=13) flat out vec4 waterViewInfo;
            #endif
            struct MeshLight { vec4 positionRadius; vec4 color; };
            struct MeshLighting { vec4 ambientScale; ivec4 meta; MeshLight lights[8]; vec4 surfaceOrigin; vec4 surfaceU; vec4 surfaceV; vec4 material; ivec4 materialMaps; vec4 viewCamera; vec4 surfaceTangent; vec4 surfaceBitangent; vec4 environment[6]; };
            layout(std430, set = 1, binding = 0) readonly buffer MeshLightBuffer { MeshLighting meshLights[]; };
            void vertexEnvironment(int index,vec3 position,vec3 N)
            {
                if(meshLights[index].environment[0].w<0.5)return;
                vec3 V=normalize(meshLights[index].viewCamera.xyz-position);
                if(dot(N,V)<0.0)N=-N;
                vec3 R=reflect(-V,N);
                vec3 xp=meshLights[index].environment[0].rgb,xn=meshLights[index].environment[1].rgb;
                vec3 yp=meshLights[index].environment[2].rgb,yn=meshLights[index].environment[3].rgb;
                vec3 zp=meshLights[index].environment[4].rgb,zn=meshLights[index].environment[5].rgb;
                vec3 mean=(xp+xn+yp+yn+zp+zn)*(1.0/6.0),n2=N*N,r2=R*R;
                vec3 diffuse=(N.x>=0.0?xp:xn)*n2.x+(N.y>=0.0?yp:yn)*n2.y+(N.z>=0.0?zp:zn)*n2.z;
                vec3 reflected=(R.x>=0.0?xp:xn)*r2.x+(R.y>=0.0?yp:yn)*r2.y+(R.z>=0.0?zp:zn)*r2.z;
                vec4 material=meshLights[index].material;
                float rough=(OpenRuneFixedPbr || material.w>0.5)?material.y:sqrt(sqrt(2.0/(material.y+2.0)));
                // These probes contain only broad room color, so evaluate their
                // smooth direction weights per vertex. Direct lights and normal
                // maps still use per-fragment shading and actual roughness.
                environmentDiffuse=mix(mean,diffuse,0.5)*0.32;
                environmentSpecular=mix(mean,reflected,(1.0-rough)*0.9)*(1.0-rough*0.5)*0.85;
            }


			void main()
			{
				vec3 renderPosition=aPosition;
                #ifdef CREST_WATER
                // Skybox water is a distant backdrop with its own miniature coordinate scale.
                // Animate its shading, but keep its authored horizon geometry flat.
                // Gameplay water volumes are flat. From below, keep a stable carrier
                // plane and animate refraction/normals, rather than letting waves
                // expose alternating above-water BSP slivers at grazing angles.
                float crestGeometryFade=smoothstep(-24.0,24.0,aNormal.z-aPosition.z);
                // Main water stores its geometry-enable bit in texCoord3.y.
                // Skybox water uses that lane for the main camera's height.
                if(uintBitsToFloat(padding3)>.5 && aTexCoord3.x>.5 && aTexCoord3.y>.5 && crestGeometryFade>0.0)
                    renderPosition+=crestDisplacement(aPosition.xy,aColor.a,vec2(uintBitsToFloat(padding1),uintBitsToFloat(padding2)))*crestGeometryFade;
                #endif
                gl_Position = objectToProjection * vec4(renderPosition, 1.0);
                #ifdef USE_CLIP_DISTANCE
				gl_ClipDistance[0] = dot(nearClip, objectToView * vec4(renderPosition, 1.0));
                #endif
				flags = aFlags;
                meshPosition = (aFlags & (65536u|524288u))!=0u ? aPosition : vec3(0.0);
                meshNormal = (aFlags & 65536u)!=0u ? aNormal : vec3(0.0);
                #ifdef CREST_WATER
                waterViewInfo=aTexCoord3.x>.5?vec4(aNormal,1):vec4(uintBitsToFloat(padding1),uintBitsToFloat(padding2),aTexCoord3.y,0);
                if(aTexCoord3.x<.5)meshNormal=aNormal; // Main-world skybox ray.
                #endif
                environmentDiffuse=environmentSpecular=vec3(0);
                if((aFlags&65536u)!=0u)vertexEnvironment(aTextureBinds.y,aPosition,normalize(aNormal));
                else if((aFlags&262144u)!=0u) {
                    int index=int(aFlags>>20);
                    vec4 origin=meshLights[index].surfaceOrigin,u=meshLights[index].surfaceU,v=meshLights[index].surfaceV;
                    vertexEnvironment(index,origin.xyz+u.xyz*aTexCoord2.x+v.xyz*aTexCoord2.y,vec3(origin.w,u.w,v.w));
                }

                reliefViewPosition = (objectToView * vec4(aPosition,1.0)).xyz;
				texCoord = aTexCoord;
				texCoord2 = aTexCoord2;
				texCoord3 = aTexCoord3;
				texCoord4 = aTexCoord4;
				color = aColor;
				#ifndef NO_HIT_OUTPUT
			hitIndex = uHitIndex;
			#endif
				textureBinds = aTextureBinds;
			}
		)";
	}

    else if (filename == "shaders/Shadow.vert")
    {
        return R"(
            layout(push_constant) uniform Push { mat4 worldToShadow; };
            layout(location=0) in uint aFlags;
            layout(location=1) in vec3 aPosition;
            layout(location=2) in vec2 aUV;
            layout(location=7) in ivec4 aTextures;
            layout(location=0) out vec2 uv;
            layout(location=1) flat out int tex;
            layout(location=2) flat out uint masked;
            void main() { gl_Position=worldToShadow*vec4(aPosition,1); uv=aUV; tex=aTextures.x; masked=aFlags; }
        )";
    }
    else if (filename == "shaders/Shadow.frag")
    {
        return R"(
            #ifdef NO_BINDLESS
            layout(binding=0) uniform sampler2D texDiffuse;
            #else
            layout(binding=0) uniform sampler2D textures[];
            #endif
            layout(location=0) in vec2 uv;
            layout(location=1) flat in int tex;
            layout(location=2) flat in uint masked;
            #ifdef NO_BINDLESS
            void main() { if(masked!=0u && texture(texDiffuse,uv).a<0.5) discard; }
            #else
            void main() { if(masked!=0u && texture(textures[nonuniformEXT(tex)],uv).a<0.5) discard; }
            #endif
        )";
    }
	else if (filename == "shaders/Scene.frag")
	{
		return std::string("#define SHADOW_CAPACITY ")+std::to_string(RuneShadows::Capacity)+"\n#define SHADOW_COLUMNS "+std::to_string(RuneShadows::Columns)+"\n#define SHADOW_ROWS "+std::to_string(RuneShadows::Rows)+"\n#define SHADOW_SLOT_BITS "+std::to_string(RuneShadows::Slots::Bits)+"\n#define SHADOW_SLOT_MASK "+std::to_string(RuneShadows::Slots::Mask)+"u\n"+R"(
			layout(constant_id=1001) const bool OpenRuneFixedRemastered=false;
            layout(constant_id=1002) const bool OpenRuneFixedPbr=false;
            #ifdef NO_BINDLESS
            layout(binding = 0) uniform sampler2D texDiffuse;
            layout(binding = 1) uniform sampler2D texMacro;
            layout(binding = 2) uniform sampler2D texDetail;
            layout(binding = 3) uniform sampler2D texLightmap;
            layout(binding = 4) uniform sampler2D texShadow0;
            layout(binding = 5) uniform sampler2D texShadow1;
            #else
            layout(binding = 0) uniform sampler2D textures[];
            #endif

			layout(location = 0) flat in uint flags;
			layout(location = 1) centroid in vec2 texCoord;
			layout(location = 2) in vec2 texCoord2;
			layout(location = 3) in vec2 texCoord3;
			layout(location = 4) in vec2 texCoord4;
			layout(location = 5) in vec4 color;
			#ifndef NO_HIT_OUTPUT
			layout(location = 6) flat in uint hitIndex;
			#endif
			layout(location = 7) flat in ivec4 textureBinds;
            layout(location = 8) in vec3 reliefViewPosition;
            layout(location = 9) centroid in vec3 meshPosition;
            layout(location = 10) centroid in vec3 meshNormal;
            layout(location = 11) in vec3 environmentDiffuse;
            layout(location = 12) in vec3 environmentSpecular;
            #ifdef CREST_WATER
            layout(location=13) flat in vec4 waterViewInfo;
            #endif
            struct MeshLight { vec4 positionRadius; vec4 color; };
            struct MeshLighting { vec4 ambientScale; ivec4 meta; MeshLight lights[8]; vec4 surfaceOrigin; vec4 surfaceU; vec4 surfaceV; vec4 material; ivec4 materialMaps; vec4 viewCamera; vec4 surfaceTangent; vec4 surfaceBitangent; vec4 environment[6]; };
            layout(std430, set = 1, binding = 0) readonly buffer MeshLightBuffer { MeshLighting meshLights[]; };

            struct ShadowLight { mat4 worldToShadow; vec4 position; };
            #ifdef UNIFORM_SHADOW_DATA
            layout(std140, set=1, binding=1) uniform ShadowLightingBuffer {
            #else
            layout(std430, set=1, binding=1) readonly buffer ShadowLightingBuffer {
            #endif
                ShadowLight shadowLights[SHADOW_CAPACITY]; vec4 lightingCamera; mat4 waterWorldToClip; vec4 waterParameters;
                vec4 contactCenters[8]; vec4 contactPlanes[8]; vec4 waterRipples[8];
                vec4 dynamicLightPosRadius[16]; vec4 dynamicLightColor[16]; vec4 dynamicLightMeta;
            };
            layout(set=1, binding=2) uniform sampler2D dynamicShadow;
            layout(set=1, binding=3) uniform sampler2D waterReflection;
            layout(set=1,binding=7)uniform sampler2D crestDepth;
            #ifdef CREST_WATER
            layout(set=1,binding=5)uniform sampler2DArray crestFoam;
            layout(set=1,binding=6)uniform sampler2D crestBackground;
            #endif
            bool remastered() { return OpenRuneFixedRemastered || lightingCamera.w > 0.5; }

            float contactShadow(vec3 position, vec3 normal, int mask)
            {
                if(!remastered()) return 1.0;
                #ifdef CULL_LIGHTING
                if(mask==0) return 1.0;
                #endif
                float occlusion=0.0;
                for(int i=0;i<8;++i) {
                    #ifdef CULL_LIGHTING
                    if((mask & (1<<i))==0) continue;
                    #endif
                    vec4 plane=contactPlanes[i];
                    if(plane.w<=0.0) continue;
                    vec3 delta=position-contactCenters[i].xyz;
                    float height=dot(delta,plane.xyz);
                    // Restrict the footprint to the traced ground plane: no
                    // shadows painted onto walls or a floor underneath it.
                    if(abs(height)>=2.0 || abs(dot(normal,plane.xyz))<0.85) continue;
                    float r2=max(dot(delta,delta)-height*height,0.0)*contactCenters[i].w;
                    float footprint=1.0-smoothstep(0.0,1.0,r2);
                    float planeFade=1.0-smoothstep(0.5,2.0,abs(height));
                    occlusion=max(occlusion,plane.w*footprint*planeFade);
                }
                return 1.0-occlusion;
            }

            LIGHTP float localLightBoost(LIGHTP float normalizedDistance)
            {
                // Keep the authored room exposure. Extra diffuse energy belongs
                // near the source, not across its entire influence radius.
                return 1.0+0.20*(1.0-smoothstep(0.15,0.55,normalizedDistance));
            }

            float movingShadow(int slot, vec3 position, vec3 N, vec3 lightDirection)
            {
                if(slot<0 || slot>=SHADOW_CAPACITY || shadowLights[slot].position.w<=0.0) return 1.0;
                vec3 lightPosition=shadowLights[slot].position.xyz;
                #ifdef CULL_LIGHTING
                vec3 L=lightDirection;
                #else
                vec3 L=normalize(lightPosition-position);
                #endif
                N=dot(N,L)>=0.0?N:-N; // BSP and masked meshes can be two-sided.
                // A world-space normal offset avoids acne on bright grazing surfaces like snow.
                float ndotl=abs(dot(N,L));
                vec4 projected=shadowLights[slot].worldToShadow*vec4(position+N*(0.25+0.55*(1.0-ndotl)),1);
                if(projected.w<=0.0) return 1.0;
                vec3 q=projected.xyz/projected.w;
                if(q.z<=0.0 || q.z>=1.0 || max(abs(q.x),abs(q.y))>=1.0) return 1.0;
                vec2 texSize=vec2(textureSize(dynamicShadow,0));
                vec2 texel=1.0/texSize;
                vec2 tileOrigin=vec2(float(slot%SHADOW_COLUMNS),float(slot/SHADOW_COLUMNS))/vec2(SHADOW_COLUMNS,SHADOW_ROWS);
                vec2 tileSize=1.0/vec2(SHADOW_COLUMNS,SHADOW_ROWS);
                vec2 tileMin=tileOrigin+texel*3.5;
                vec2 tileMax=tileOrigin+tileSize-texel*3.5;
                vec2 uv=tileOrigin+(q.xy*0.5+0.5)*tileSize;
                float bias=0.00004+0.00005*(1.0-ndotl);
                float refZ=q.z-bias;
                // Per-pixel interleaved gradient rotation to eliminate shadow banding.
                float angle=fract(52.9829189*fract(dot(gl_FragCoord.xy,vec2(0.06711056,0.00583715))))*6.2831853;
                float cs=cos(angle),sn=sin(angle);
                mat2 rot=mat2(cs,-sn,sn,cs);
#ifdef MOBILE_FAST_SHADOWS
                // Mobile TBDR fast soft shadows: 4-tap rotated Poisson bilinear gather
                // (16 samples instead of 48-sample PCSS). Cuts Mali shadow cost by ~67%.
                vec2 poisson4[4]=vec2[4](
                    vec2(-0.613392, 0.617481),
                    vec2( 0.645680, 0.493210),
                    vec2(-0.817194,-0.271096),
                    vec2( 0.196164,-0.838620)
                );
                float visibility=0.0;
                for(int t=0;t<4;++t) {
                    vec2 suv=clamp(uv+(rot*poisson4[t])*(texel*1.65),tileMin,tileMax);
                    vec2 f=fract(suv*texSize-0.5);
                    vec4 compared=step(vec4(refZ),textureGather(dynamicShadow,suv));
                    visibility+=mix(mix(compared.w,compared.z,f.x),mix(compared.x,compared.y,f.x),f.y);
                }
                visibility*=0.25;
                float edge=1.0-smoothstep(0.88,0.99,max(abs(q.x),abs(q.y)));
                return mix(1.0,visibility,edge*shadowLights[slot].position.w);
#else
                // Contact-hardening shadows (PCSS): 4-tap rotated blocker search with
                // fast early-out on unoccluded pixels, followed by variable-penumbra
                // 8-tap rotated Poisson bilinear gather (32 samples).
                vec2 poisson[8]=vec2[8](
                    vec2(-0.613392, 0.617481), vec2( 0.170019,-0.040254),
                    vec2(-0.299417, 0.791925), vec2( 0.645680, 0.493210),
                    vec2(-0.651784, 0.717887), vec2( 0.421003, 0.027070),
                    vec2(-0.817194,-0.271096), vec2( 0.196164,-0.838620)
                );
                float blockerSum=0.0;
                float blockerCount=0.0;
                for(int b=0;b<4;++b) {
                    vec2 buv=clamp(uv+(rot*poisson[b*2])*(texel*4.5),tileMin,tileMax);
                    vec4 bd=textureGather(dynamicShadow,buv);
                    vec4 occ=step(bd,vec4(refZ));
                    blockerSum+=dot(bd,occ);
                    blockerCount+=dot(vec4(1.0),occ);
                }
                if(blockerCount<0.5) return 1.0;
                float avgBlocker=blockerSum/blockerCount;
                // Convert depth separation into penumbra radius: crisp near feet/walls,
                // smoothly softer farther from the caster.
                float receiverDist=max(refZ-avgBlocker,0.0);
                float radius=clamp(0.85+receiverDist*1600.0,0.85,5.25);
                float visibility=0.0;
                for(int t=0;t<8;++t) {
                    vec2 suv=clamp(uv+(rot*poisson[t])*(texel*radius),tileMin,tileMax);
                    vec2 f=fract(suv*texSize-0.5);
                    vec4 compared=step(vec4(refZ),textureGather(dynamicShadow,suv));
                    visibility+=mix(mix(compared.w,compared.z,f.x),mix(compared.x,compared.y,f.x),f.y);
                }
                visibility*=0.125;
                float edge=1.0-smoothstep(0.88,0.99,max(abs(q.x),abs(q.y)));
                return mix(1.0,visibility,edge*shadowLights[slot].position.w);
#endif
            }

            LIGHTP vec3 materialHighlight(LIGHTP vec3 V,LIGHTP vec3 N,LIGHTP vec3 L,LIGHTP vec3 light,LIGHTP vec4 material,LIGHTP vec3 albedo)
            {
                if((OpenRuneFixedPbr || material.w>0.5)) {
                    if(dot(N,L)<=0.0 || dot(N,V)<=0.0)return vec3(0);
                    // GGX distribution, Schlick Fresnel and separable Smith
                    // visibility. High precision prevents half-float overflow
                    // at grazing angles. Roughness floor limits specular aliasing.
                    float rough=max(material.y,0.22),a=rough*rough,a2=a*a;
                    // Very rough dielectrics have a broad, weak specular lobe.
                    // Its bounded diffuse-limit approximation saves the full
                    // microfacet evaluation on stone/cloth, without losing it
                    // on metal, wet materials or smoother skin/armor regions.
                    if(rough>=0.65 && material.z<0.05)return light*vec3(0.0125)*mix(0.5,1.0,clamp(material.x,0.0,1.0));
                    vec3 H=L+V;H*=inversesqrt(max(dot(H,H),1e-12));
                    float nh=max(dot(N,H),0.0),nv=max(dot(N,V),0.001),nl=max(dot(N,L),0.001);
                    float denominator=nh*nh*(a2-1.0)+1.0;
                    float distribution=a2/(3.14159265*denominator*denominator);
                    float k=(rough+1.0)*(rough+1.0)*0.125;
                    float visibility=0.25/((nv*(1.0-k)+k)*(nl*(1.0-k)+k));
                    vec3 f0=mix(vec3(0.04),clamp(albedo,0.0,0.85),clamp(material.z*2.0,0.0,1.0));
                    float vh=clamp(dot(V,H),0.0,1.0),f=1.0-vh,f2=f*f;
                    vec3 fresnel=f0+(1.0-f0)*f2*f2*f;
                    return light*min(distribution*visibility*fresnel,vec3(2.0))*mix(0.5,1.0,clamp(material.x,0.0,1.0));
                }
                vec3 H=L+V;H*=inversesqrt(max(dot(H,H),1e-12));
                LIGHTP float spec=pow(max(dot(N,H),0.0),material.y)*material.x;
                return light*spec*mix(vec3(1),albedo,material.z);
            }

            LIGHTP vec3 mappedNormal(int index,vec3 position,vec2 uv,LIGHTP vec3 N,LIGHTP vec3 albedo,inout LIGHTP vec4 material)
            {
                #ifdef NO_BINDLESS
                return N;
                #else
                if(!remastered() || meshLights[index].materialMaps.y==0) return N;
                LIGHTP vec4 packed=texture(textures[nonuniformEXT(meshLights[index].materialMaps.x)],uv);
                #ifdef CULL_LIGHTING
                if(meshLights[index].surfaceBitangent.w>0.5) {
                    vec3 T=meshLights[index].surfaceTangent.xyz;
                    vec3 B=meshLights[index].surfaceBitangent.xyz;
                    LIGHTP vec3 n=packed.rgb*2.0-1.0;
                    N=normalize(T*n.x+B*n.y+N*n.z);
                } else
                #endif
                {
                vec3 dpdx=dFdx(position),dpdy=dFdy(position); vec2 du=dFdx(uv),dv=dFdy(uv);
                float det=du.x*dv.y-du.y*dv.x;
                if(abs(det)>1e-10) {
                    vec3 T=(dpdx*dv.y-dpdy*du.y)/det;
                    T-=N*dot(N,T); T*=inversesqrt(max(dot(T,T),1e-12));
                    vec3 B=normalize(cross(N,T))*sign(det);
                    // Match UV handedness even on mirrored actor triangles.
                    vec3 rawB=(dpdy*du.x-dpdx*dv.x)/det;
                    if(dot(B,rawB)<0.0)B=-B;
                    LIGHTP vec3 n=packed.rgb*2.0-1.0;
                    N=normalize(T*n.x+B*n.y+N*n.z);
                }
                }
                LIGHTP float rough=clamp(packed.a,0.16,0.98);
                material.y=(OpenRuneFixedPbr || material.w>0.5)?rough:clamp(2.0/(rough*rough*rough*rough)-2.0,4.0,128.0);
                material.x*=mix(1.85,0.52,rough);
                if(meshLights[index].materialMaps.w!=0) {
                    LIGHTP vec2 response=texture(textures[nonuniformEXT(meshLights[index].materialMaps.z)],uv).rg;
                    material.x=response.r*mix(1.85,0.52,rough);
                    material.z=response.g;
                } else if(rough<0.46) {
                    // Pseudo-PBR per-texel metallic inference for steel/chainmail/bronze
                    // on textures without authored response maps; warm flesh stays matte.
                    LIGHTP float maxC=max(albedo.r,max(albedo.g,albedo.b));
                    LIGHTP float minC=min(albedo.r,min(albedo.g,albedo.b));
                    LIGHTP float chroma=maxC-minC;
                    LIGHTP float luma=dot(albedo,vec3(0.2126,0.7152,0.0722));
                    LIGHTP float warmth=albedo.r-0.5*(albedo.g+albedo.b);
                    LIGHTP float isSteel=(1.0-smoothstep(0.06,0.16,chroma))*smoothstep(0.14,0.34,luma)*(1.0-smoothstep(0.04,0.11,warmth));
                    LIGHTP float isBronze=smoothstep(0.10,0.22,albedo.r-albedo.b)*smoothstep(0.05,0.16,albedo.g-albedo.b)*smoothstep(0.20,0.42,luma)*(1.0-smoothstep(0.22,0.38,rough));
                    LIGHTP float smoothMask=1.0-smoothstep(0.24,0.46,rough);
                    LIGHTP float inferredMetal=clamp(max(isSteel,isBronze*0.85)*smoothMask,0.0,1.0);
                    material.z=max(material.z,inferredMetal*0.46);
                    material.x=max(material.x,inferredMetal*0.78);
                }
                return N;
                #endif
            }

            LIGHTP vec3 environmentLighting(int index,vec3 N,vec3 V,vec4 material,vec3 albedo,inout LIGHTP vec3 highlights)
            {
                if(meshLights[index].environment[0].w<0.5)return vec3(0);
                LIGHTP float metal=clamp(material.z*2.0,0.0,1.0);
                LIGHTP float rough=(OpenRuneFixedPbr || material.w>0.5)
                    ? clamp(material.y,0.16,0.98)
                    : clamp(sqrt(sqrt(2.0/(max(material.y,4.0)+2.0))),0.16,0.98);
                LIGHTP vec3 f0=mix(vec3(0.04),clamp(albedo,0.0,0.88),metal);
                LIGHTP float f=1.0-clamp(abs(dot(N,V)),0.0,1.0),f2=f*f;
                // Roughness-attenuated grazing Fresnel so polished steel and wet ice
                // reflect the environment probe while matte stone stays grounded.
                LIGHTP vec3 fresnel=f0+(max(vec3(1.0-rough),f0)-f0)*f2*f2*f;
                LIGHTP float envSpecWeight=mix(1.45,0.16,rough*rough);
                highlights+=environmentSpecular*fresnel*envSpecWeight;
                return environmentDiffuse*(1.0-metal*0.85);
            }

            LIGHTP float torchFlicker(vec3 lightPos, LIGHTP vec3 col)
            {
                if (col.r <= col.g * 1.15 || col.r <= col.b * 1.45) return 1.0;
                float p = dot(lightPos, vec3(0.037, 0.053, 0.029));
                float t = waterParameters.x;
                return 1.0 + 0.055 * sin(t * 7.3 + p) + 0.035 * sin(t * 13.7 + p * 1.9);
            }

            LIGHTP vec3 pixelLighting(LIGHTP vec3 albedo, out LIGHTP vec3 highlights)
            {
                int index = textureBinds.y;
                LIGHTP vec4 ambientScale = meshLights[index].ambientScale;
                int count = meshLights[index].meta.x;
                LIGHTP vec3 N = meshNormal * inversesqrt(max(dot(meshNormal,meshNormal),1e-12));
                LIGHTP vec3 total = vec3(0.0);
                highlights=vec3(0);
                LIGHTP vec3 viewDirection=normalize(meshLights[index].viewCamera.xyz-meshPosition);
                LIGHTP vec4 material=meshLights[index].material;
                N=mappedNormal(index,meshPosition,texCoord,N,albedo,material);
                int shadowIndex=meshLights[index].meta.w;

                for (int i=0; i<8; i++)
                {
                    if (i >= count) break;
                    vec4 positionRadius = meshLights[index].lights[i].positionRadius;
                    vec3 L = positionRadius.xyz - meshPosition;
                    float lensqr = dot(L,L);
                    float distsqr = lensqr * positionRadius.w;
                    if (distsqr < 1.0)
                    {
                        float v = sqrt(distsqr + 0.0001);
                        LIGHTP float falloff = min((1.0 + 2.0*v*v*v - 3.0*v*v)/v, 1.0);
                        LIGHTP float d = dot(L * inversesqrt(max(lensqr,1e-12)), N);
                        LIGHTP vec3 light=meshLights[index].lights[i].color.rgb;
                        #ifdef CULL_LIGHTING
                        // Back-facing one-sided light has zero diffuse and specular
                        // weight. Keep the authored two-sided mesh path intact.
                        if(((flags & 131072u)==0u && d<=0.0) || all(equal(light,vec3(0)))) continue;
                        #endif
                        if(remastered())
                        {
                            LIGHTP vec3 lightDir=L*inversesqrt(max(lensqr,1e-12));
                            int slot=int((uint(shadowIndex)>>(i*SHADOW_SLOT_BITS))&SHADOW_SLOT_MASK)-1;
                            LIGHTP float visibility=movingShadow(slot,meshPosition,N,lightDir);
                            LIGHTP vec3 energy=light*falloff*visibility*torchFlicker(positionRadius.xyz,light);
                            total+=energy*((flags & 131072u)!=0u ? abs(d) : max(d,0.0))*localLightBoost(v);
                            highlights+=materialHighlight(viewDirection,N,lightDir,energy*3.0,material,albedo)*max(d,0.0);
                        }
                        else total += light * falloff * ((flags & 131072u)!=0u ? abs(d) : max(d,0.0));
                    }
                }
                // Bound diffuse illumination like the original; specular
                // highlights retain their separate headroom and shadowing.
                if(remastered()) {
                    vec3 bounce=environmentLighting(index,N,viewDirection,material,albedo,highlights);
                    return clamp((ambientScale.rgb*0.72+total*ambientScale.a)*3.0+bounce,0.0,1.0);
                }
                if (remastered() && dynamicLightMeta.x > 0.5)
                {
                    int dynCount = int(dynamicLightMeta.x + 0.5);
                    for (int di = 0; di < 16; ++di)
                    {
                        if (di >= dynCount) break;
                        vec4 pr = dynamicLightPosRadius[di];
                        vec3 L = pr.xyz - meshPosition;
                        float lensqr = dot(L, L);
                        float distsqr = lensqr * pr.w;
                        if (distsqr < 1.0)
                        {
                            float invLen = inversesqrt(max(lensqr, 1e-12));
                            LIGHTP vec3 lightDir = L * invLen;
                            LIGHTP float d = dot(lightDir, N);
                            if ((flags & 131072u) == 0u && d <= 0.0) continue;
                            float v = sqrt(distsqr + 0.0001);
                            LIGHTP float falloff = min((1.0 + 2.0 * v * v * v - 3.0 * v * v) / v, 1.0);
                            LIGHTP vec3 lc = dynamicLightColor[di].rgb;
                            LIGHTP float nd = (flags & 131072u) != 0u ? (0.35 + 0.65 * abs(d)) : max(d, 0.0);
                            total += lc * (falloff * nd * 0.55);
                            highlights += materialHighlight(viewDirection, N, lightDir, lc * (falloff * 0.65), material, albedo);
                        }
                    }
                }
                return min((ambientScale.rgb + total*ambientScale.a)*3.0, vec3(1.0));
            }

            #ifdef NO_DISCARD
            // Opaque draws cannot discard coverage. Let depth rejection happen
            // before the expensive lighting shader; fading/masked draws use
            // separate shaders so their holes still preserve background depth.
            layout(early_fragment_tests) in;
            #endif
			layout(location = 0) out vec4 outColor;
			#ifndef NO_HIT_OUTPUT
			layout(location = 1) out uint outHitIndex;
			#endif

			vec4 darkClamp(vec4 c)
			{
				// Make all textures a little darker as some of the textures (i.e coronas) never become completely black as they should have
				float cutoff = 3.1/255.0;
				return vec4(clamp((c.rgb - cutoff) / (1.0 - cutoff), 0.0, 1.0), c.a);
			}

			#ifdef NO_BINDLESS
			vec4 textureTex(vec2 uv) { return texture(texDiffuse, uv); }
			vec4 textureMacro(vec2 uv) { return texture(texMacro, uv); }
			vec4 textureDetail(vec2 uv) { return texture(texDetail, uv); }
			vec4 textureLightmap(vec2 uv) { return texture(texLightmap, uv); }
			#else
			vec4 textureTex(vec2 uv) { return texture(textures[nonuniformEXT(textureBinds.x)], uv); }
			vec4 textureMacro(vec2 uv) { return texture(textures[nonuniformEXT(textureBinds.y)], uv); }
			vec4 textureDetail(vec2 uv) { return texture(textures[nonuniformEXT(textureBinds.z)], uv); }
			vec4 textureLightmap(vec2 uv) { return texture(textures[nonuniformEXT(textureBinds.w)], uv); }
			#endif

            LIGHTP vec3 surfacePixelLighting(LIGHTP vec3 baseLight,vec2 materialUV,LIGHTP vec3 albedo,out LIGHTP vec3 highlights)
            {
                int index = int(flags >> 20);
                ivec4 meta = meshLights[index].meta;
                vec4 origin = meshLights[index].surfaceOrigin;
                vec4 u = meshLights[index].surfaceU, v = meshLights[index].surfaceV;
                // Like meshPosition, receiver coordinates must stay inside the
                // covered primitive at MSAA edges for conservative CPU bounds.
                #ifdef SHADOW_RECEIVER_BOUNDS
                vec2 receiverUV=interpolateAtCentroid(texCoord2);
                #else
                vec2 receiverUV=texCoord2;
                #endif
                vec3 position = origin.xyz + u.xyz * receiverUV.x + v.xyz * receiverUV.y;
                LIGHTP vec3 N = vec3(origin.w, u.w, v.w);
                float contact=contactShadow(position,N,int(meshLights[index].surfaceTangent.w));
                highlights=vec3(0);
                // Ambient-only floors also receive contact shadows, retaining
                // their existing baked brightness everywhere outside the feet.
                if(meta.x==0 && meshLights[index].environment[0].w<0.5) return baseLight*contact;
                #ifdef NO_BINDLESS
                LIGHTP vec4 shadow0 = texture(texShadow0, texCoord2);
                LIGHTP vec4 shadow1 = meta.x > 4 ? texture(texShadow1, texCoord2) : vec4(0);
                #else
                LIGHTP vec4 shadow0 = texture(textures[nonuniformEXT(meta.y)], texCoord2);
                LIGHTP vec4 shadow1 = meta.x > 4 ? texture(textures[nonuniformEXT(meta.z)], texCoord2) : vec4(0);
                #endif
                #ifdef CULL_LIGHTING
                // Fully occluded baked light masks cannot contribute diffuse or
                // specular lighting. Avoid normal/response maps and the light loop.
                if(meshLights[index].environment[0].w<0.5 && all(lessThanEqual(shadow0,vec4(0))) && all(lessThanEqual(shadow1,vec4(0))))
                    return baseLight*(remastered()?0.72:1.0)*contact;
                #endif
                if(remastered() && (flags & 1024u)!=0u && meshLights[index].materialMaps.y==0)
                {
                    #ifdef NO_BINDLESS
                    vec3 packed=texture(texMacro,materialUV).rgb*2.0-1.0;
                    #else
                    vec3 packed=texture(textures[nonuniformEXT(textureBinds.y)],materialUV).rgb*2.0-1.0;
                    #endif
                    vec3 T=normalize(u.xyz), B=normalize(v.xyz);
                    float fade=1.0-smoothstep(300.0,850.0,length(reliefViewPosition));
                    float strength=float((flags>>12)&3u)*0.30*fade;
                    N=normalize(N+strength*(T*packed.x+B*packed.y));
                }
                float time = meshLights[index].ambientScale.w;
                LIGHTP vec3 total = baseLight*(remastered() && meta.x>0?0.72:1.0);
                if (remastered())
                {
                    int overflowMask = int(meshLights[index].ambientScale.x + 0.5);
                    if (overflowMask != 0)
                    {
                        LIGHTP float overflowVis = 1.0;
                        for (int s = 0; s < SHADOW_CAPACITY; ++s)
                        {
                            if ((overflowMask & (1 << s)) == 0) continue;
                            vec3 L = shadowLights[s].position.xyz - position;
                            float dist = length(L);
                            if (dist < 1e-4) continue;
                            LIGHTP vec3 lightDir = L / dist;
                            LIGHTP float facing = abs(dot(lightDir, N));
                            LIGHTP float vis = movingShadow(s, position, N, lightDir);
                            overflowVis *= mix(1.0, mix(0.32, 1.0, vis), clamp(facing * 1.4, 0.25, 1.0));
                        }
                        total *= overflowVis;
                    }
                }
                LIGHTP vec3 viewDirection=normalize(meshLights[index].viewCamera.xyz-position);
                LIGHTP vec4 material=meshLights[index].material;
                N=mappedNormal(index,position,materialUV,N,albedo,material);
                for (int i=0; i<8; i++)
                {
                    if (i >= meta.x) break;
                    LIGHTP float shadow = i < 4 ? shadow0[i] : shadow1[i-4];
                    #ifdef CULL_LIGHTING
                    // Exactly-zero baked visibility cannot contribute diffuse
                    // or specular energy; avoid all subsequent dynamic work.
                    if(shadow<=0.0) continue;
                    #endif
                    vec4 positionRadius = meshLights[index].lights[i].positionRadius;
                    vec3 L = positionRadius.xyz - position;
                    float lensqr = dot(L,L), distsqr = lensqr * positionRadius.w;
                    if (distsqr < 1.0)
                    {
                        LIGHTP vec4 lightColor = meshLights[index].lights[i].color;
                        // Preserve the authored two-sided BSP response and shadow
                        // masks. Only evaluate distance/angle continuously here.
                        float distance = sqrt(max(lensqr,1e-12));
                        float unitDistance = max(sqrt(distsqr),1e-6);
                        LIGHTP float falloff = min((1.0+2.0*unitDistance*unitDistance*unitDistance-3.0*distsqr)/unitDistance,1.0);
                        LIGHTP float angle = abs(dot(L / distance,N));
                        LIGHTP float wave = lightColor.w == 0.0 ? 1.0 : 0.6+0.4*sin(distance*0.04+time*lightColor.w);
                        if(remastered())
                        {
                            int slot=int((uint(meta.w)>>(i*SHADOW_SLOT_BITS))&SHADOW_SLOT_MASK)-1;
                            LIGHTP float visibility=movingShadow(slot,position,N,L/distance);
                            LIGHTP vec3 energy=lightColor.rgb*falloff*wave*shadow*visibility*torchFlicker(positionRadius.xyz,lightColor.rgb);
                            total+=energy*angle*localLightBoost(unitDistance);
                            LIGHTP vec3 facingN=dot(N,(OpenRuneFixedPbr || material.w>0.5)?viewDirection:L)>=0.0?N:-N;
                            highlights+=materialHighlight(viewDirection,facingN,L/distance,energy*2.0,material,albedo)*angle;
                        }
                        else total += min(lightColor.rgb * falloff * angle * wave * shadow,vec3(1.0));
                    }
                }
                if(remastered())total+=environmentLighting(index,N,viewDirection,material,albedo,highlights);
                if(remastered() && waterParameters.z>0.5 && position.z<waterParameters.y-2.0 && N.z>0.15) {
                    float subDepth=waterParameters.y-position.z;
                    if(subDepth<360.0) {
                        float depthFade=(1.0-smoothstep(140.0,360.0,subDepth))*smoothstep(2.0,14.0,subDepth)*smoothstep(0.15,0.55,N.z);
                        float ct=waterParameters.x;
                        vec2 cp=position.xy*0.045;
                        float w1=sin(cp.x*1.3+ct*1.8+sin(cp.y*1.1-ct*1.3));
                        float w2=sin(cp.y*1.4-ct*1.5+cos(cp.x*1.2+ct*1.1));
                        float caust=pow(clamp(0.5+0.5*(w1*w2),0.0,1.0),3.0);
                        total+=vec3(0.14,0.24,0.26)*(caust*depthFade);
                    }
                }
                if (remastered() && dynamicLightMeta.x > 0.5)
                {
                    int dynCount = int(dynamicLightMeta.x + 0.5);
                    for (int di = 0; di < 16; ++di)
                    {
                        if (di >= dynCount) break;
                        vec4 pr = dynamicLightPosRadius[di];
                        vec3 L = pr.xyz - position;
                        float lensqr = dot(L, L);
                        float distsqr = lensqr * pr.w;
                        if (distsqr < 1.0)
                        {
                            float invLen = inversesqrt(max(lensqr, 1e-12));
                            LIGHTP vec3 lightDir = L * invLen;
                            float unitDist = max(sqrt(distsqr), 1e-6);
                            LIGHTP float falloff = min((1.0 + 2.0 * unitDist * unitDist * unitDist - 3.0 * distsqr) / unitDist, 1.0);
                            LIGHTP float angle = max(dot(lightDir, N), 0.0);
                            if (angle <= 0.0) continue;
                            LIGHTP vec3 lc = dynamicLightColor[di].rgb;
                            total += lc * (falloff * angle * 0.65);
                            highlights += materialHighlight(viewDirection, N, lightDir, lc * (falloff * 0.70), material, albedo);
                        }
                    }
                }
                highlights*=contact;
                return clamp(total,0.0,1.0)*contact;
            }

			void main()
			{
				float actorXBlending = (flags & 32) != 0 ? 1.5 : 1.0;
				float oneXBlending = (flags & 64) != 0 ? 1.0 : 2.0;
                bool remasteredSurface=(flags & 262144u)!=0u && (meshLights[int(flags>>20)].meta.x>0 || meshLights[int(flags>>20)].environment[0].w>0.5);
                bool remasteredShading=remastered() && ((flags & 65536u)!=0u || remasteredSurface);

				#ifdef WATER_SURFACE
                const bool water=true;
                #else
                const bool water=false;
                #endif
                vec2 wave=vec2(0);
                #ifdef WATER_SURFACE
                #ifdef CREST_WATER_ONLY
                { // Dedicated pipeline: omit dormant material and legacy-water paths.
                #else
                if(waterParameters.w>1.5) {
                #endif
                    #ifdef CREST_WATER_DEBUG
                    outColor=waterViewInfo.w>.5?vec4(0,1,0,1):vec4(1,0,1,1);
                    #ifndef NO_HIT_OUTPUT
                    outHitIndex=hitIndex;
                    #endif
                    return;
                    #endif
                    float t=waterParameters.x;
                    vec2 p=meshPosition.xy;
                    #ifdef CREST_WATER
                    vec3 waterPosition=meshPosition;
                    if(waterViewInfo.w<.5) {
                        float rayZ=abs(meshNormal.z)>.0001?meshNormal.z:(meshNormal.z<0.0?-.0001:.0001);
                        float cameraHeight=waterViewInfo.z-waterParameters.y;
                        // Crossing the gameplay water plane must not collapse
                        // every projected point onto the camera (undefined normals).
                        if(abs(cameraHeight)<.5)cameraHeight=rayZ<0.0?.5:-.5;
                        float distanceAlongRay=clamp(-cameraHeight/rayZ,.001,1e6);
                        waterPosition=waterViewInfo.xyz+meshNormal*distanceAlongRay;
                        waterPosition.z=waterParameters.y;
                    }
                    p=waterPosition.xy;
                    vec3 crestD=crestDisplacement(p,color.a,waterViewInfo.xy);
                    vec3 crestP=waterPosition+crestD;
                    vec3 N=normalize(cross(dFdx(crestP),dFdy(crestP)));
                    if(N.z<0.0)N=-N;
                    vec2 gradient=-N.xy/max(abs(N.z),.15);
                    #else
                    // Two broad, non-aligned currents bend every ripple band.
                    // Local energy varies too, avoiding equally spaced comb-like ridges.
                    // Reuses the two cross-modulation oscillators; no extra samples/pass.
                    vec2 flow=sin(vec2(dot(p,vec2(.0091,.0137))+t*.17,
                                       dot(p,vec2(-.0113,.0079))-t*.13));
                    vec2 q=p+vec2(flow.x+.35*flow.y,flow.y-.30*flow.x)*24.0;
                    vec4 phase=vec4(dot(q,vec2(.035,.013))-t*.65,
                                    dot(q,vec2(-.079,.156))+t*1.23,
                                    dot(q,vec2(.322,.179))-t*1.87,
                                    dot(q,vec2(-.571,.346))+t*2.43);
                    vec4 bandFade=1.0-smoothstep(vec4(.45),vec4(2.2),fwidth(phase));
                    vec4 energy=.65+.35*vec4(flow.x,flow.y,-flow.x,-flow.y);
                    vec4 slopes=cos(phase)*bandFade*energy*vec4(.10,.14,.11,.08);
                    vec2 gradient=slopes.x*vec2(.938,.349)+slopes.y*vec2(-.452,.892)+slopes.z*vec2(.874,.486)+slopes.w*vec2(-.855,.518);
                    vec3 N=normalize(vec3(-gradient,1));
                    #endif
                    // Interactive organic small waves & sloshing wakes from wading/splashing players and bots.
                    float wakeFoam=0.0;
                    {
                        vec2 wakeGrad=vec2(0.0);
                        float depthMask=smoothstep(0.5,4.0,color.a);
                        float warp=sin(p.x*0.045+t*2.1)*cos(p.y*0.045-t*1.7)*10.0;
                        for(int ri=0;ri<8;++ri) {
                            vec4 rip=waterRipples[ri];
                            if(rip.w<=0.0)continue;
                            float age=t-rip.z;
                            if(age<=0.0 || age>2.8)continue;
                            vec2 rd=p-rip.xy;
                            float dist=length(rd);
                            if(dist<0.5 || dist>280.0)continue;
                            float r0=14.0+age*72.0;
                            float delta=(dist+warp)-r0;
                            float width=34.0+age*22.0;
                            float env=exp(-(delta*delta)/(width*width));
                            if(env<0.002)continue;
                            float centerFade=smoothstep(14.0,38.0,dist);
                            float fade=rip.w*depthMask*centerFade*exp(-age*1.05)/(1.0+dist*0.011)*smoothstep(0.0,0.08,age);
                            float ph=delta*0.13;
                            float slope=1.65*fade*env*(0.13*cos(ph)-(2.0*delta/(width*width))*sin(ph));
                            vec2 dir=rd/dist;
                            vec2 tang=vec2(-dir.y,dir.x);
                            float crossChop=sin(dot(p,tang)*0.09+t*2.6)*0.22*fade*env;
                            wakeGrad+=dir*slope+tang*crossChop;
                            wakeFoam+=max(0.0,sin(ph))*env*fade*0.24;
                        }
                        if(dot(wakeGrad,wakeGrad)>1e-8) {
                            gradient+=wakeGrad;
                            N=normalize(vec3(-gradient,1.0));
                        }
                    }
                    #ifdef CREST_WATER
                    vec3 V=normalize(waterViewInfo.xyz-waterPosition);
                    #else
                    vec3 V=normalize(lightingCamera.xyz-meshPosition);
                    #endif
                    if(V.z<0.0)N=-N;
                    float nv=clamp(dot(N,V),0.0,1.0);
                    float fresnel=.02+.98*pow(1.0-nv,5.0);
                    float depth=clamp(color.a,1.0,2048.0);
                    float deep=1.0-exp(-depth*.006);
                    vec3 environment=waterWorldToClip[0].rgb;
                    float outdoors=waterWorldToClip[0].w;
                    vec3 sourceColor=vec3(0),lighting=vec3(0),body=vec3(0);
                    float brightness=0;
                    #ifdef CREST_WATER
                    if(outdoors>.5) {
                        // Shared ocean tint/exposure: miniature skybox lightmaps
                        // must not create a second material at the horizon.
                        // No legacy animated-water/lightmap fetches on this path.
                        vec3 basin=vec3(.21,.32,.36)*clamp(environment*1.5,vec3(.35),vec3(1));
                        body=mix(basin*vec3(.78,1.02,1.08),basin*vec3(.38,.68,.78),deep);
                        brightness=dot(body,vec3(.2126,.7152,.0722));
                    } else
                    #endif
                    {
                        sourceColor=darkClamp(textureTex(texCoord+gradient*.012)).rgb;
                        vec3 authored=sourceColor;
                        float sourceLuma=dot(authored,vec3(.2126,.7152,.0722));
                        vec3 hue=clamp(authored/max(sourceLuma,.06),vec3(.35),vec3(1.8));
                        // Retain hue, not baked pseudo-waves in original textures.
                        authored=vec3(.21,.32,.36)*mix(vec3(1),hue,.35)*(.75+.25*sourceLuma);
                        lighting=(flags&1u)!=0u?clamp(textureLightmap(texCoord2).rgb*2.0,vec3(0),vec3(1)):color.rgb;
                        vec3 base=clamp(authored*lighting,vec3(0),vec3(1));
                        brightness=dot(base,vec3(.2126,.7152,.0722));
                        body=mix(base*vec3(.78,1.02,1.08),base*vec3(.38,.68,.78),deep);
                        #ifndef CREST_WATER
                        body*=.91+.09*sin(phase.x+sin(phase.y)*.65);
                        #endif
                    }
                    vec3 R=reflect(-V,N);
                    // Indoor caustic textures are often the only authored light
                    // cues on translucent water. Preserve their energy rather
                    // than replacing a bright basin with dark absorption.
                    if(outdoors<.5)body=mix(body,sourceColor*lighting*.65,.65);
                    vec3 room=body*.85+environment*.15;
                    vec3 sky=mix(room,max(environment,vec3(.04,.06,.08)),outdoors);
                    float horizon=pow(1.0-clamp(abs(R.z),0.0,1.0),3.0);
                    #ifndef NO_BINDLESS
                    if(outdoors>.5 && waterWorldToClip[3].x>.5) {
                        int skyIndex=int(waterWorldToClip[3].x)-1;
                        vec2 skyUV=R.xy/(abs(R.z)+.35)*.65+vec2(waterParameters.x*.001,0);
                        vec3 skyDetail=texture(textures[nonuniformEXT(skyIndex)],skyUV).rgb;
                        sky=mix(sky,skyDetail,.65);
                    }
                    #endif
                    sky*=.75+.55*horizon;
                    float direct=waterWorldToClip[1].w;
                    vec3 lightVector=direct>.01?waterWorldToClip[1].xyz-meshPosition:waterWorldToClip[1].xyz;
                    vec3 L=lightVector*inversesqrt(max(dot(lightVector,lightVector),1e-8));
                    if(direct<.01) {L=normalize(vec3(.35,-.45,1));direct=outdoors*.65;}
                    vec3 H=V+L;H*=inversesqrt(max(dot(H,H),1e-8));
                    float roughness=.12+clamp(length(fwidth(N))*1.3,0.0,.25);
                    float power=clamp(2.0/(roughness*roughness)-2.0,12.0,150.0);
                    float sparkle=pow(max(dot(N,H),0.0),power)*direct;
                    vec3 lamp=waterWorldToClip[2].rgb;
                    lamp=mix(vec3(.95,.98,1),clamp(lamp,vec3(0),vec3(1)),step(.01,dot(lamp,lamp)));
                    #ifdef CREST_WATER
                    vec3 refracted=body;
                    if(waterViewInfo.w>.5) {
                    vec2 screenUV=gl_FragCoord.xy/vec2(textureSize(crestBackground,0));
                    // Distort colour, not the optical thickness. A warped depth
                    // lookup can jump from a shallow floor to sky/foreground and
                    // make an otherwise static riverbed flash dark/bright.
                    vec2 offset=gradient*(V.z<0.0?.002:.008);
                    float maxOffset=V.z<0.0?.004:.008;
                    offset*=maxOffset/sqrt(dot(offset,offset)+maxOffset*maxOffset);
                    vec2 refractedUV=clamp(screenUV+offset,vec2(.001),vec2(.999));
                    ivec2 depthSize=textureSize(crestDepth,0);
                    ivec2 basePixel=clamp(ivec2(gl_FragCoord.xy),ivec2(0),depthSize-1);
                    ivec2 shiftedPixel=clamp(ivec2(refractedUV*vec2(depthSize)),ivec2(0),depthSize-1);
                    // Never bilinearly interpolate unrelated foreground/floor depths.
                    float baseDepth=texelFetch(crestDepth,basePixel,0).r;
                    float shiftedDepth=texelFetch(crestDepth,shiftedPixel,0).r;
                    float floorDistance=.9/max(1.0000305-baseDepth,.00003);
                    float shiftedDistance=.9/max(1.0000305-shiftedDepth,.00003);
                    float surfaceDistance=.9/max(1.0000305-gl_FragCoord.z,.00003);
                    float safeRefraction=smoothstep(0.0,12.0,shiftedDistance-surfaceDistance);
                    safeRefraction*=1.0-smoothstep(24.0,96.0,abs(shiftedDistance-floorDistance));
                    vec3 sceneColour=mix(texture(crestBackground,screenUV).rgb,
                                         texture(crestBackground,refractedUV).rgb,safeRefraction);
                    // From below, only camera-to-surface is in water. Beyond is air.
                    float thickness=clamp(V.z<0.0?surfaceDistance:floorDistance-surfaceDistance,0.0,2048.0);
                    vec3 transmission=exp(-vec3(.015,.006,.0035)*thickness);
                    refracted=sceneColour*transmission+body*(1.0-transmission);
                    }
                    // From beneath the surface, transmit the scene above it;
                    // do not paint an unlit fake sky onto the water's underside.
                    #ifdef WATER_SSR
                    if(waterViewInfo.w>.5 && V.z>0.05) {
                        vec2 ssrUV=gl_FragCoord.xy/vec2(textureSize(crestBackground,0));
                        ivec2 ssrDepthSize=textureSize(crestDepth,0);
                        float ign=fract(52.9829189*fract(dot(gl_FragCoord.xy,vec2(0.06711056,0.00583715))));
                        vec2 rayStep=vec2(gradient.x*0.018,-0.026-abs(gradient.y)*0.010);
                        vec2 curUV=ssrUV+rayStep*(0.5+ign);
                        for(int s=0;s<8;++s) {
                            if(curUV.x<=0.01||curUV.x>=0.99||curUV.y<=0.01||curUV.y>=0.99) break;
                            ivec2 dp=clamp(ivec2(curUV*vec2(ssrDepthSize)),ivec2(0),ssrDepthSize-1);
                            float sd=texelFetch(crestDepth,dp,0).r;
                            if(sd<0.9992 && sd<gl_FragCoord.z-0.0002) {
                                vec3 hitCol=texture(crestBackground,curUV).rgb;
                                float edgeFade=smoothstep(0.01,0.12,curUV.x)*smoothstep(0.99,0.88,curUV.x)*smoothstep(0.01,0.14,curUV.y);
                                float distFade=1.0-float(s)/8.0;
                                sky=mix(sky,hitCol,clamp(edgeFade*distFade*0.72,0.0,0.72));
                                break;
                            }
                            curUV+=rayStep;
                        }
                    }
                    #endif
                    if(waterViewInfo.w>.5 && V.z<0.0)fresnel*=.20;
                    vec3 waterColor=mix(refracted,sky,fresnel)+lamp*sparkle*(.35+brightness*.7);
                    #else
                    vec3 waterColor=mix(body,sky,.18+.78*fresnel)+lamp*sparkle*(.35+brightness*.7);
                    #endif
                    #ifdef CREST_WATER
                    float foam=0.0;
                    foam=max(foam,textureLod(crestFoam,vec3(p/80.0,2.0),0.0).r);
                    foam=max(foam,textureLod(crestFoam,vec3(p/160.0,3.0),0.0).r);
                    foam=max(foam,textureLod(crestFoam,vec3(p/320.0,4.0),0.0).r);
                    foam=max(foam,textureLod(crestFoam,vec3(p/640.0,5.0),0.0).r);
                    foam=max(foam,textureLod(crestFoam,vec3(p/1280.0,6.0),0.0).r);
                    foam=max(foam,textureLod(crestFoam,vec3(p/2560.0,7.0),0.0).r);
                    // Body-specific shallow depth keeps shoreline foam attached
                    // to Rune's actual basin, not a global ocean elevation.
                    float shore=(1.0-smoothstep(2.0,36.0,depth))*.25;
                    foam=clamp(foam+shore+wakeFoam,0.0,.82);
                    #else
                    float crest=dot(sin(phase)*bandFade,vec4(.45,.30,.17,.08));
                    float foam=clamp(smoothstep(.82,.99,crest)*.09*(.3+.7*brightness)+wakeFoam,0.0,.75);
                    #endif
                    #ifdef CREST_WATER
                    waterColor=mix(waterColor,vec3(max(brightness*.85,.30)),foam);
                    #else
                    waterColor=mix(waterColor,vec3(brightness*.85),foam);
                    #endif
                    if((flags&8u)!=0u) {vec4 fog=textureDetail(texCoord4);waterColor=mix(waterColor,clamp(fog.rgb/max(fog.a,.001),vec3(0),vec3(1)),clamp(fog.a,0.0,.25));}
                    float opacity=(flags&131072u)!=0u?1.0:clamp(.18+.25*deep+.48*fresnel,.18,.95);
                    #ifdef CREST_WATER
                    opacity=1.0; // Refraction already contains the background.
                    #endif
                    outColor=vec4(clamp(waterColor,vec3(0),vec3(1.2))*opacity,opacity);
                    #ifndef NO_HIT_OUTPUT
                    outHitIndex=hitIndex;
                    #endif
                    return;
                }
                #endif
                if(water) {
                    float t=waterParameters.x;
                    vec2 p=meshPosition.xy;
                    wave=vec2(sin(dot(p,vec2(.035,.013))+t*1.1)+.45*sin(dot(p,vec2(-.019,.06))-t*1.7),
                              cos(dot(p,vec2(.021,-.033))-t*.9)+.4*cos(dot(p,vec2(.057,.017))+t*1.5));
                }
                vec2 materialUV=texCoord+wave*0.009;
                float reliefShade=1.0;
                if ((flags & 512) != 0)
                {
                    vec2 du=dFdx(texCoord),dv=dFdy(texCoord);
                    float fade=1.0-smoothstep(220.0,650.0,length(reliefViewPosition));
                    if((flags & 2048)!=0 && fade>0.0)
                    {
                        vec3 px=dFdx(reliefViewPosition),py=dFdy(reliefViewPosition);
                        float determinant=du.x*dv.y-du.y*dv.x;
                        if(abs(determinant)>1e-10)
                        {
                            vec3 T=(px*dv.y-py*du.y)/determinant;
                            vec3 B=(py*du.x-px*dv.x)/determinant;
                            float tl=length(T),bl=length(B);
                            T/=max(tl,0.0001); B/=max(bl,0.0001);
                            vec3 N=normalize(cross(T,B));
                            vec3 V=normalize(-reliefViewPosition);
                            if(dot(N,V)<0.0) N=-N;
                            vec3 tangentView=vec3(dot(V,T),dot(V,B),dot(V,N));
                            // Quality scales actual ray steps and depth, never geometry.
                            int quality=int((flags>>14)&3u);
                            int steps=quality==1 ? 4 : quality==3 ? 16 : 8;
                            float height=quality==1 ? 0.35 : quality==3 ? 1.05 : 0.7;
                            // Explicit gradients keep mip choice stable through the loop.
                            vec2 stepUV=tangentView.xy/max(tangentView.z,0.3)*vec2(height/max(tl,1.0),height/max(bl,1.0))*fade/float(steps);
                            vec2 cursor=texCoord;
                            float layer=0.0;
                            for(int i=0;i<steps;i++)
                            {
                                #ifdef NO_BINDLESS
                                float depth=1.0-textureGrad(texMacro,cursor,du,dv).a;
                                #else
                                float depth=1.0-textureGrad(textures[nonuniformEXT(textureBinds.y)],cursor,du,dv).a;
                                #endif
                                if(layer>=depth) break;
                                cursor-=stepUV;layer+=1.0/float(steps);
                            }
                            materialUV=cursor;
                        }
                    }
                    // Tangent-space lighting is constant per surface: compute it
                    // on the CPU, avoiding a derivative basis at every normal-only pixel.
                    if((flags & 1024)!=0 && fade>0.0 && dot(color.rgb,color.rgb)>0.1)
                    {
                        #ifdef NO_BINDLESS
                        vec3 packed=normalize(textureGrad(texMacro,materialUV,du,dv).rgb*2.0-1.0);
                        #else
                        vec3 packed=normalize(textureGrad(textures[nonuniformEXT(textureBinds.y)],materialUV,du,dv).rgb*2.0-1.0);
                        #endif
                        vec3 L=normalize(color.rgb);
                        int quality=int((flags>>12)&3u);
                        float strength=quality==1 ? 0.25 : quality==3 ? 0.70 : 0.45;
                        reliefShade=1.0+strength*fade*(max(dot(packed,L),0.0)-max(L.z,0.0));
                    }
                }
                vec4 albedo=darkClamp(textureTex(materialUV));
                vec3 highlights=vec3(0);
                vec4 lightingColor=color;
                if((flags & 65536u)!=0u) lightingColor=vec4(pixelLighting(albedo.rgb,highlights),color.a);
                outColor = albedo * ((flags & 512)!=0 ? vec4(1.0) : lightingColor);
                if(remastered() && remasteredSurface) reliefShade=1.0;
                outColor.rgb *= reliefShade;
				outColor.rgb *= actorXBlending;

				if ((flags & 2) != 0) // Macro texture
				{
					outColor *= darkClamp(textureMacro(texCoord3));
				}

				if ((flags & 1) != 0) // Lightmap
				{
					vec3 surfaceLight = textureLightmap(texCoord2).rgb;
                    if ((flags & 262144u)!=0u) surfaceLight = surfacePixelLighting(surfaceLight,materialUV,albedo.rgb,highlights);
                    outColor.rgb *= (remastered() && (flags & 262144u)!=0u ? surfaceLight : clamp(surfaceLight, 0.0, 1.0)) * oneXBlending;
				}

                if(remasteredShading)
                {
                    outColor.rgb+=highlights;
                    #ifdef RIM_LIGHTING
                    if ((flags & 65536u) != 0u)
                    {
                        vec3 rimV = normalize(lightingCamera.xyz - meshPosition);
                        vec3 rimN = normalize(meshNormal);
                        float rim = pow(1.0 - clamp(abs(dot(rimN, rimV)), 0.0, 1.0), 3.2);
                        vec3 rimTint = max(highlights * 1.4 + environmentDiffuse * 0.65, vec3(0.09, 0.08, 0.07));
                        outColor.rgb += rimTint * (rim * 0.24);
                    }
                    #endif
                    // Wet specular sheen on crimson blood decals and damp stone surfaces.
                    if (!water && albedo.r > albedo.g * 1.65 && albedo.r > albedo.b * 1.65 && albedo.r > 0.12)
                    {
                        vec3 wetV = normalize(lightingCamera.xyz - meshPosition);
                        vec3 wetN = normalize(vec3(0.0, 0.0, 1.0));
                        vec3 wetH = normalize(wetV + normalize(vec3(0.35, -0.45, 0.82)));
                        float wetSpec = pow(max(dot(wetN, wetH), 0.0), 42.0);
                        float wetFres = 0.06 + 0.94 * pow(1.0 - clamp(abs(dot(wetN, wetV)), 0.0, 1.0), 4.0);
                        outColor.rgb += (vec3(0.45, 0.36, 0.32) + highlights * 0.8) * (wetSpec * 0.55 + wetFres * 0.12);
                    }
                    vec3 excess=max(outColor.rgb-vec3(0.65),vec3(0));
                    outColor.rgb=min(outColor.rgb,vec3(0.65))+0.55*(1.0-exp(-excess/0.55));
                }
                float waterOpacity=1.0;
                if(water) {
                    vec3 N=normalize(vec3(wave*.16,1));
                    vec3 V=normalize(lightingCamera.xyz-meshPosition);
                    float fresnel=.045+.955*pow(1.0-clamp(dot(N,V),0.0,1.0),5.0);
                    if(waterParameters.w>.5) {
                        // Analytic environment approximation: the authored lit
                        // water supplies local color/brightness, avoiding a blue
                        // sky pasted into caves. No reflected objects or image.
                        vec3 R=reflect(-V,N);
                        float horizon=pow(1.0-clamp(abs(R.z),0.0,1.0),3.0);
                        float illumination=clamp(dot(outColor.rgb,vec3(.2126,.7152,.0722)),0.0,1.0);
                        vec3 tint=mix(outColor.rgb,vec3(illumination),.45);
                        vec3 environment=tint*(.65+.70*horizon)+vec3(.12,.15,.17)*illumination;
                        float glint=pow(max(dot(R,normalize(vec3(.35,-.45,1))),0.0),32.0);
                        outColor.rgb=mix(outColor.rgb,environment,.18+.70*fresnel)
                            +vec3(.55,.62,.65)*illumination*glint*.35;
                    } else {
                        vec4 projected=waterWorldToClip*vec4(meshPosition,1);
                        vec2 uv=projected.xy/max(projected.w,.001)*.5+.5;
                        float edge=1.0-smoothstep(.87,1.0,max(abs(uv.x*2-1),abs(uv.y*2-1)));
                        vec3 reflected=texture(waterReflection,clamp(uv+wave*.006,vec2(.002),vec2(.998))).rgb;
                        float reflectionWeight=clamp((.16+.80*fresnel)*edge,0.0,.96);
                        outColor.rgb=mix(outColor.rgb,reflected,reflectionWeight);
                    }
                    waterOpacity=(flags&131072u)!=0u?1.0:.40+.54*fresnel;
                    outColor.a=1.0;
                }
                if ((flags & 4) != 0) // Detail texture
				{
					float fadedistance = 380.0f;
					float a = clamp(2.0f - (1.0f / gl_FragCoord.w) / fadedistance, 0.0f, 1.0f);
					vec4 detailColor = (textureDetail(texCoord4) - 0.5) * 0.8 + 1.0;
					outColor.rgb = mix(outColor.rgb, outColor.rgb * detailColor.rgb, a);
				}
				else if ((flags & 8) != 0) // Fog map
				{
					vec4 fogcolor = textureDetail(texCoord4);
					outColor.rgb = fogcolor.rgb + outColor.rgb * (1.0 - fogcolor.a);
				}
				else if ((flags & 16) != 0) // Fog color
				{
					vec4 fogcolor = vec4(texCoord2, texCoord3);
					outColor.rgb = fogcolor.rgb + outColor.rgb * (1.0 - fogcolor.a);
				}

				#ifdef HEIGHT_FOG
				if (remasteredShading && !water && (flags & (262144u | 1048576u)) != 1048576u && (flags & (262144u | 2097152u)) != 2097152u && ((flags & 1u) != 0u || (flags & 65536u) != 0u))
				{
					float fogDist = length(meshPosition - lightingCamera.xyz);
					if (fogDist > 300.0 && fogDist < 9000.0)
					{
						float heightAboveFloor = max(meshPosition.z - (lightingCamera.z - 64.0), 0.0);
						float heightFalloff = exp(-heightAboveFloor * 0.0045);
						float distFactor = smoothstep(300.0, 2600.0, fogDist);
						float fogAmount = clamp(distFactor * heightFalloff * 0.36, 0.0, 0.36);
						vec3 fogTint = mix(vec3(0.07, 0.10, 0.14), max(environmentDiffuse, vec3(0.05, 0.07, 0.10)) * 0.65, 0.55);
						outColor.rgb = mix(outColor.rgb, fogTint, fogAmount);
					}
				}
				#endif

				#if defined(ALPHATEST)
				if (outColor.a < 0.5) discard;
				#endif

				float ceiling = remasteredShading ? 1.2 : 1.0;
                outColor = clamp(outColor, vec4(0), vec4(vec3(ceiling), 1.0));
				if(water)outColor*=waterOpacity;
                // Premultiplied actor opacity, after fog and texture alpha testing.
				// Masked texels stay holes even when the whole actor is fading.
				if ((flags & 128) != 0) outColor *= clamp(texCoord4.x, 0.0, 1.0);
				// Soft particles: smoothly fade translucent fire/smoke/mist billboards
				// near solid world geometry using the captured opaque scene depth.
				if (remasteredShading && !water && (flags & (262144u | 1048576u)) == 1048576u)
				{
					ivec2 depthSize = textureSize(crestDepth, 0);
					if (depthSize.x > 1 && depthSize.y > 1)
					{
						vec2 suv = clamp(gl_FragCoord.xy / vec2(depthSize), vec2(0.0), vec2(1.0));
						float bgDepth = texture(crestDepth, suv).r;
						if (bgDepth < 0.9999 && bgDepth > gl_FragCoord.z)
						{
							float zBg = 1.0 / max(1.0000305 - (bgDepth - 0.1) / 0.9, 0.000031);
							float zPart = 1.0 / max(1.0000305 - (gl_FragCoord.z - 0.1) / 0.9, 0.000031);
							outColor *= clamp((zBg - zPart) / 24.0, 0.0, 1.0);
						}
					}
				}
                #ifndef NO_DISCARD
				if ((flags & 256) != 0)
				{
					// All player/equipment surfaces share the same screen coverage.
					// Surviving samples write depth, so eyes/front faces cannot bleed
					// through the back while the world remains visible in the gaps.
					const int bayer[64] = int[64](
						0,32,8,40,2,34,10,42, 48,16,56,24,50,18,58,26,
						12,44,4,36,14,46,6,38, 60,28,52,20,62,30,54,22,
						3,35,11,43,1,33,9,41, 51,19,59,27,49,17,57,25,
						15,47,7,39,13,45,5,37, 63,31,55,23,61,29,53,21);
					ivec2 pixel = ivec2(gl_FragCoord.xy) & ivec2(7);
					float threshold = (float(bayer[pixel.y * 8 + pixel.x]) + 0.5) / 64.0;
					if (clamp(texCoord4.x, 0.0, 1.0) < threshold) discard;
				}

                #endif
				#ifndef NO_HIT_OUTPUT
			outHitIndex = hitIndex;
			#endif
			}
		)";
	}
	else if (filename == "shaders/PPStep.vert")
	{
		return R"(
			layout(location = 0) out vec2 texCoord;

			vec2 positions[6] = vec2[](
				vec2(-1.0, -1.0),
				vec2( 1.0, -1.0),
				vec2(-1.0,  1.0),
				vec2(-1.0,  1.0),
				vec2( 1.0, -1.0),
				vec2( 1.0,  1.0)
			);

			void main()
			{
				vec4 pos = vec4(positions[gl_VertexIndex], 0.0, 1.0);
				gl_Position = pos;
				texCoord = pos.xy * 0.5 + 0.5;
			}
		)";
	}
	else if (filename == "shaders/Ssao.frag")
	{
		return R"(
			layout(push_constant) uniform PresentPushConstants
			{
				float Contrast;
				float Saturation;
				float Brightness;
				float HdrScale;
				vec4 GammaCorrection;
				vec4 TextureRow0;
				vec4 TextureRow1;
				vec4 SourceSize;
				int Upscale;
				float AdaptiveSharpness;
				float ShadowLift;
				float AmbientOcclusion;
				int AmbientSamples;
				float TaaBlend;
				float SmaaStrength;
				int HalfResAo;
				vec4 Underwater;
			};

			#ifdef DEPTH_MULTISAMPLED
			layout(binding = 0) uniform sampler2DMS texDepth;
			#else
			layout(binding = 0) uniform sampler2D texDepth;
			#endif
			layout(location = 0) in vec2 texCoord;
			layout(location = 0) out vec4 outColor;

			float sceneDepth(ivec2 pixel)
			{
				#ifdef DEPTH_MULTISAMPLED
				pixel = clamp(pixel, ivec2(0), textureSize(texDepth) - ivec2(1));
				#else
				pixel = clamp(pixel, ivec2(0), textureSize(texDepth, 0) - ivec2(1));
				#endif
				return texelFetch(texDepth, pixel, 0).r;
			}
			float viewDistance(float depth)
			{
				return 1.0 / max(1.0000305 - (depth - 0.1) / 0.9, 0.000031);
			}
			void main()
			{
				ivec2 pixel = ivec2(texCoord * SourceSize.zw);
				float center = sceneDepth(pixel);
				if (center < 0.15 || center > 0.9999)
				{
					outColor = vec4(1.0, 65000.0, 0.0, 1.0);
					return;
				}
				float centerDistance = viewDistance(center);
				float baseRadius = clamp((SourceSize.w / 720.0) * (180.0 / max(centerDistance, 24.0)), 4.0, 28.0);
				float range = clamp(centerDistance * 0.16, 10.0, 96.0);
				float ign = fract(52.9829189 * fract(dot(gl_FragCoord.xy, vec2(0.06711056, 0.00583715))));
				float baseAngle = ign * 3.14159265;
				float occlusion = 0.0;
				int dirs = AmbientSamples <= 4 ? 2 : 4;
				int rings = AmbientSamples >= 16 ? 2 : 1;
				float angleStep = 3.14159265 / float(dirs);
				for (int d = 0; d < dirs; d++)
				{
					float angle = baseAngle + float(d) * angleStep;
					vec2 dir = vec2(cos(angle), sin(angle));
					for (int r = 1; r <= rings; r++)
					{
						float ringScale = (rings == 1) ? 0.75 : (0.5 * float(r));
						ivec2 off = ivec2(round(dir * (baseRadius * ringScale)));
						float posDist = viewDistance(sceneDepth(pixel + off));
						float negDist = viewDistance(sceneDepth(pixel - off));
						float posDelta = centerDistance - posDist;
						float negDelta = centerDistance - negDist;
						float posW = 1.0 - smoothstep(range * 0.4, range, abs(posDelta));
						float negW = 1.0 - smoothstep(range * 0.4, range, abs(negDelta));
						float pairDelta = centerDistance - 0.5 * (posDist + negDist);
						float pairOcc = smoothstep(0.25, 2.5, pairDelta) *
							(1.0 - smoothstep(range * 0.3, range, pairDelta)) *
							min(posW, negW);
						occlusion += pairOcc;
					}
				}
				float vis = clamp(1.0 - AmbientOcclusion * 1.65 * (occlusion / float(dirs * rings)), 0.25, 1.0);
				outColor = vec4(vis, min(centerDistance, 65000.0), 0.0, 1.0);
			}
		)";
	}
	else if (filename == "shaders/Present.frag")
	{
		return R"(
			layout(push_constant) uniform PresentPushConstants
			{
				float Contrast;
				float Saturation;
				float Brightness;
				float HdrScale;
				vec4 GammaCorrection;
				vec4 TextureRow0;
				vec4 TextureRow1;
                vec4 SourceSize;
                int Upscale;
				float AdaptiveSharpness;
				float ShadowLift;
				float AmbientOcclusion;
				int AmbientSamples;
				float TaaBlend;
				float SmaaStrength;
				int HalfResAo;
                vec4 Underwater;
			};

			layout(binding = 0) uniform sampler2D texSampler;
			layout(binding = 1) uniform sampler2D texDither;
			#ifdef DEPTH_MULTISAMPLED
			layout(binding = 2) uniform sampler2DMS texDepth;
			#else
			layout(binding = 2) uniform sampler2D texDepth;
			#endif
			#ifdef AMBIENT_OCCLUSION
			layout(binding = 4) uniform sampler2D texAo;
			#endif
			layout(binding = 3) uniform sampler2D taaHistory;
			layout(std140, binding = 5) uniform PresentEffectsUBO
			{
				mat4 reprojectMatrix;
				mat4 invViewProj;
				mat4 viewProj;
				vec4 cameraPosAndTime;
				vec4 effectStrengths;
				vec4 volLightPosRadius[8];
				vec4 volLightColorStr[8];
				vec4 sunDirColor;
				vec4 jitterAndMeta;
				vec4 actorBox[16];
				vec4 actorVelDepth[16];
			};
			layout(location = 0) in vec2 texCoord;
			layout(location = 0) out vec4 outColor;

        )" + std::string(SGSRShader) + std::string(CASShader) + R"(
			float sceneDepth(ivec2 pixel)
			{
				#ifdef DEPTH_MULTISAMPLED
				pixel = clamp(pixel, ivec2(0), textureSize(texDepth) - ivec2(1));
				#else
				pixel = clamp(pixel, ivec2(0), textureSize(texDepth, 0) - ivec2(1));
				#endif
				return texelFetch(texDepth, pixel, 0).r;
			}
			#ifdef AMBIENT_OCCLUSION
			float viewDistance(float depth)
			{
				return 1.0 / max(1.0000305 - (depth - 0.1) / 0.9, 0.000031);
			}
			float ambientVisibility(vec2 uv)
			{
				ivec2 pixel = ivec2(uv * SourceSize.zw);
				float center = sceneDepth(pixel);
				if (center < 0.15 || center > 0.9999) return 1.0;
				float centerDistance = viewDistance(center);
				if (HalfResAo != 0)
				{
					// Depth-aware 4-tap bilateral upsample of the half-res SSAO buffer.
					vec2 aoSize = vec2(textureSize(texAo, 0));
					vec2 aoCoord = uv * aoSize - 0.5;
					ivec2 base = ivec2(floor(aoCoord));
					vec2 f = clamp(aoCoord - vec2(base), 0.0, 1.0);
					ivec2 maxCoord = ivec2(aoSize) - ivec2(1);
					float invRange = 1.0 / clamp(centerDistance * 0.14, 6.0, 64.0);
					float sumVis = 0.0;
					float sumW = 0.0;
					for (int dy = 0; dy <= 1; dy++)
					{
						float wy = (dy == 0) ? (1.0 - f.y) : f.y;
						for (int dx = 0; dx <= 1; dx++)
						{
							float wx = (dx == 0) ? (1.0 - f.x) : f.x;
							vec2 tap = texelFetch(texAo, clamp(base + ivec2(dx, dy), ivec2(0), maxCoord), 0).rg;
							float depthDiff = abs(centerDistance - tap.g) * invRange;
							float w = (wx * wy) / (1.0 + depthDiff * depthDiff * 8.0);
							sumVis += tap.r * w;
							sumW += w;
						}
					}
					return sumW > 1e-4 ? clamp(sumVis / sumW, 0.25, 1.0) : 1.0;
				}
				// Resolution- and distance-scaled radius with per-pixel IGN rotation
				// so crevice AO stays consistent from 800p Steam Deck to 4K without halos.
				float baseRadius = clamp((SourceSize.w / 720.0) * (180.0 / max(centerDistance, 24.0)), 4.0, 28.0);
				float range = clamp(centerDistance * 0.16, 10.0, 96.0);
				float ign = fract(52.9829189 * fract(dot(gl_FragCoord.xy, vec2(0.06711056, 0.00583715))));
				float baseAngle = ign * 3.14159265;
				float occlusion = 0.0;
				int dirs = AmbientSamples <= 4 ? 2 : 4;
				int rings = AmbientSamples >= 16 ? 2 : 1;
				float angleStep = 3.14159265 / float(dirs);
				for (int d = 0; d < dirs; d++)
				{
					float angle = baseAngle + float(d) * angleStep;
					vec2 dir = vec2(cos(angle), sin(angle));
					for (int r = 1; r <= rings; r++)
					{
						float ringScale = (rings == 1) ? 0.75 : (0.5 * float(r));
						ivec2 off = ivec2(round(dir * (baseRadius * ringScale)));
						float posDist = viewDistance(sceneDepth(pixel + off));
						float negDist = viewDistance(sceneDepth(pixel - off));
						// Reject large foreground depth discontinuities so silhouettes do not halo.
						float posDelta = centerDistance - posDist;
						float negDelta = centerDistance - negDist;
						float posW = 1.0 - smoothstep(range * 0.4, range, abs(posDelta));
						float negW = 1.0 - smoothstep(range * 0.4, range, abs(negDelta));
						float pairDelta = centerDistance - 0.5 * (posDist + negDist);
						float pairOcc = smoothstep(0.25, 2.5, pairDelta) *
							(1.0 - smoothstep(range * 0.3, range, pairDelta)) *
							min(posW, negW);
						occlusion += pairOcc;
					}
				}
				return clamp(1.0 - AmbientOcclusion * 1.65 * (occlusion / float(dirs * rings)), 0.25, 1.0);
			}
			#endif
			vec3 liftShadows(vec3 color)
			{
				if (ShadowLift <= 0.0) return color;
				vec3 c = clamp(color, 0.0, 1.0);
				float luminance = dot(c, vec3(0.2126, 0.7152, 0.0722));
				float gain = 1.0 + ShadowLift * pow(1.0 - luminance, 3.0);
				// Keep black black, preserve channel ratios and avoid clipping highlights.
				gain = min(gain, 1.0 / max(max(c.r, max(c.g, c.b)), 0.0001));
				return c * gain;
			}
			vec3 dither(vec3 c)
			{
				vec2 texSize = vec2(textureSize(texDither, 0));
				float threshold = texture(texDither, gl_FragCoord.xy / texSize).r;
				return floor(c.rgb * 255.0 + threshold) / 255.0;
			}

			vec3 linearHdr(vec3 c)
			{
				return pow(c, vec3(2.2)) * HdrScale;
			}

			#if defined(GAMMA_MODE_D3D9)

			vec3 gammaCorrect(vec3 c)
			{
				return pow(c, GammaCorrection.xyz);
			}

			#elif defined(GAMMA_MODE_XOPENGL)

			// Returns maximum of first 3 components
			float max3(vec3 v)
			{
				return max(max(v.x, v.y), v.z);
			}
			float max3(vec4 v)
			{
				return max(max(v.x, v.y), v.z);
			}

			// Returns square of argument
			float square_f( float f)
			{
				return f*f;
			}

			vec3 gammaCorrect(vec3 c)
			{
				c = clamp(c, 0.0, 1.0); // XOpenGLDrv doesn't use a half-float scene buffer

				if (GammaCorrection.w > 1.0)
				{
					// Obtains a multiplier required to offset value according to the following
					// formula: ((1 - (2 * value - 1)^2) * 0.25)
					// It has the shape of a parabola with roots in 0,1 and maximum at f(x=0.5)=0.25
					float CCValue = max(max3(c), 0.001);
					float CC = (1.0 - square_f(2.0 * CCValue - 1.0)) * 0.25  * (GammaCorrection.w - 1.0);
					c = clamp( c * ((CCValue+CC) / CCValue), 0.0, 1.0);
				}
				else if (GammaCorrection.w < 1.0)
				{
					// Downscale brightness
					c *= GammaCorrection.w;
				}

				return pow(c, GammaCorrection.xyz);
			}

			#endif

			#if defined(COLOR_CORRECT_MODE0)
			vec3 colorCorrect(vec3 c)
			{
				float v = c.r + c.g + c.b;
				vec3 valgray = vec3(v, v, v) * (1 - Saturation) / 3 + c * Saturation;
				vec3 val = valgray * Contrast - (Contrast - 1.0) * 0.5;
				val += Brightness * 0.5;
				return max(val, vec3(0.0, 0.0, 0.0));
			}
			#elif defined(COLOR_CORRECT_MODE1)
			vec3 colorCorrect(vec3 c)
			{
				float v = dot(c, vec3(0.3, 0.56, 0.14));
				vec3 valgray = mix(vec3(v, v, v), c, Saturation);
				vec3 val = valgray * Contrast - (Contrast - 1.0) * 0.5;
				val += Brightness * 0.5;
				return max(val, vec3(0.0, 0.0, 0.0));
			}
			#elif defined(COLOR_CORRECT_MODE2)
			vec3 colorCorrect(vec3 c)
			{
				float v = pow(dot(pow(c, vec3(2.2, 2.2, 2.2)), vec3(0.2126, 0.7152, 0.0722)), 1.0/2.2);
				vec3 valgray = mix(vec3(v, v, v), c, Saturation);
				vec3 val = valgray * Contrast - (Contrast - 1.0) * 0.5;
				val += Brightness * 0.5;
				return max(val, vec3(0.0, 0.0, 0.0));
			}
			#else
			vec3 colorCorrect(vec3 c) { return c; }
			#endif

			vec3 acesFilmic(vec3 x)
			{
				const float a = 2.51;
				const float b = 0.03;
				const float c = 2.43;
				const float d = 0.59;
				const float e = 0.14;
				return clamp((x * (a * x + b)) / (x * (c * x + d) + e), 0.0, 1.0);
			}

			vec3 screenSpaceGodRays(vec2 uv, float strength)
			{
				if (strength <= 0.001) return vec3(0.0);
				// Radial scattering from projected sun/sky direction with IGN jitter.
				vec2 lightPos = vec2(TextureRow0.w, TextureRow1.w);
				float radialFade = 1.0 - smoothstep(0.12, 0.85, length((uv - lightPos) * vec2(1.25, 1.0)));
				if (radialFade <= 0.001) return vec3(0.0);
				vec2 delta = (uv - lightPos) * (0.38 / 5.0);
				float ign = fract(52.9829189 * fract(dot(gl_FragCoord.xy, vec2(0.06711056, 0.00583715))));
				vec2 sampleUv = uv - delta * ign;
				vec3 accum = vec3(0.0);
				float decay = 1.0;
				for (int i = 0; i < 5; i++)
				{
					sampleUv -= delta;
					vec2 cuv = clamp(sampleUv, SourceSize.xy * 0.5, vec2(1.0) - SourceSize.xy * 0.5);
					vec3 s = texture(texSampler, cuv).rgb;
					float luma = dot(s, vec3(0.2126, 0.7152, 0.0722));
					float bright = smoothstep(0.74, 1.08, luma);
					accum += s * (bright * decay);
					decay *= 0.80;
				}
				return accum * (strength * 0.18 * radialFade);
			}

			float smaaLuma(vec3 c)
			{
				return dot(c, vec3(0.2126, 0.7152, 0.0722));
			}

			vec3 applySmaa(vec2 uv, vec3 baseColor)
			{
				if (SmaaStrength <= 0.001) return baseColor;
				vec2 px = SourceSize.xy;
				vec2 lo = px * 0.5;
				vec2 hi = vec2(1.0) - px * 0.5;
				float lC = smaaLuma(baseColor);
				float lN = smaaLuma(texture(texSampler, clamp(uv - vec2(0.0, px.y), lo, hi)).rgb);
				float lS = smaaLuma(texture(texSampler, clamp(uv + vec2(0.0, px.y), lo, hi)).rgb);
				float lW = smaaLuma(texture(texSampler, clamp(uv - vec2(px.x, 0.0), lo, hi)).rgb);
				float lE = smaaLuma(texture(texSampler, clamp(uv + vec2(px.x, 0.0), lo, hi)).rgb);
				float lMin = min(lC, min(min(lN, lS), min(lW, lE)));
				float lMax = max(lC, max(max(lN, lS), max(lW, lE)));
				float lRange = lMax - lMin;
				if (lRange < max(0.075, lMax * 0.125)) return baseColor;

				// 3x3 corner contrast for morphological edge orientation.
				float lNW = smaaLuma(texture(texSampler, clamp(uv + vec2(-px.x, -px.y), lo, hi)).rgb);
				float lNE = smaaLuma(texture(texSampler, clamp(uv + vec2( px.x, -px.y), lo, hi)).rgb);
				float lSW = smaaLuma(texture(texSampler, clamp(uv + vec2(-px.x,  px.y), lo, hi)).rgb);
				float lSE = smaaLuma(texture(texSampler, clamp(uv + vec2( px.x,  px.y), lo, hi)).rgb);

				float edgeH = abs(lNW - 2.0 * lW + lSW) + 2.0 * abs(lN - 2.0 * lC + lS) + abs(lNE - 2.0 * lE + lSE);
				float edgeV = abs(lNW - 2.0 * lN + lNE) + 2.0 * abs(lW - 2.0 * lC + lE) + abs(lSW - 2.0 * lS + lSE);
				bool isHoriz = edgeH >= edgeV;

				float lPos = isHoriz ? lS : lE;
				float lNeg = isHoriz ? lN : lW;
				float gPos = abs(lPos - lC);
				float gNeg = abs(lNeg - lC);
				bool stepPos = gPos >= gNeg;
				float gradScaled = 0.25 * max(gPos, gNeg);
				float lEdge = 0.5 * (lC + (stepPos ? lPos : lNeg));

				vec2 stepNormal = isHoriz ? vec2(0.0, stepPos ? px.y : -px.y) : vec2(stepPos ? px.x : -px.x, 0.0);
				vec2 stepAlong = isHoriz ? vec2(px.x, 0.0) : vec2(0.0, px.y);
				vec2 startUv = uv + stepNormal * 0.5;

				// Morphological edge-span search up to 6 pixels in each direction.
				float dNeg = 6.0, dPos = 6.0;
				float endNeg = 0.0, endPos = 0.0;
				for (int i = 1; i <= 6; i++)
				{
					float l = smaaLuma(texture(texSampler, clamp(startUv - stepAlong * float(i), lo, hi)).rgb) - lEdge;
					if (abs(l) >= gradScaled) { dNeg = float(i); endNeg = l; break; }
				}
				for (int i = 1; i <= 6; i++)
				{
					float l = smaaLuma(texture(texSampler, clamp(startUv + stepAlong * float(i), lo, hi)).rgb) - lEdge;
					if (abs(l) >= gradScaled) { dPos = float(i); endPos = l; break; }
				}

				bool closerNeg = dNeg < dPos;
				float nearest = min(dNeg, dPos);
				float span = max(dNeg + dPos, 1.0);
				bool goodSpan = ((closerNeg ? endNeg : endPos) < 0.0) != ((lC - lEdge) < 0.0);
				float blend = goodSpan ? (0.5 - nearest / span) : 0.0;
				blend = clamp(blend * SmaaStrength, 0.0, 0.5);
				if (blend <= 0.001) return baseColor;
				vec3 edgeSample = texture(texSampler, clamp(uv + stepNormal * blend, lo, hi)).rgb;
				return mix(baseColor, edgeSample, 1.0);
			}

			vec3 reconstructWorldPos(vec2 uv, float depth)
			{
				float zNdc = (depth - 0.1) / 0.9;
				vec4 clip = vec4(uv * 2.0 - 1.0, zNdc, 1.0);
				vec4 world = invViewProj * clip;
				return world.xyz / max(abs(world.w), 1e-5) * (world.w < 0.0 ? -1.0 : 1.0);
			}

			vec3 applyVolumetricFog(vec2 uv, vec3 baseColor, vec3 worldPos, float depth)
			{
				if (effectStrengths.x <= 0.001) return baseColor;
				vec3 camPos = cameraPosAndTime.xyz;
				float t = cameraPosAndTime.w;
				vec3 ray = worldPos - camPos;
				float totalDist = length(ray);
				if (totalDist < 1.0) return baseColor;
				vec3 rayDir = ray / totalDist;
				float marchDist = min(totalDist, 1400.0);
				float ign = fract(52.9829189 * fract(dot(gl_FragCoord.xy, vec2(0.06711056, 0.00583715))));
				const int steps = 12;
				float stepLen = marchDist / float(steps);
				vec3 scatter = vec3(0.0);
				for (int i = 0; i < steps; ++i)
				{
					float d = (float(i) + ign) * stepLen;
					vec3 p = camPos + rayDir * d;
					// Subtle animated 3D turbulence for swirling firelit hall atmosphere.
					float turb = 0.72 + 0.28 * sin(p.x * 0.011 + t * 0.45) * cos(p.y * 0.011 - t * 0.35) * sin(p.z * 0.015 + t * 0.25);
					vec3 stepLight = vec3(0.0);
					for (int l = 0; l < 8; ++l)
					{
						vec4 pr = volLightPosRadius[l];
						if (pr.w <= 0.0) break;
						vec3 toL = pr.xyz - p;
						float l2 = dot(toL, toL);
						float att = max(0.0, 1.0 - l2 * pr.w);
						if (att > 0.0)
						{
							vec3 lDir = toL * inversesqrt(max(l2, 1e-4));
							// Henyey-Greenstein forward scattering phase (g = 0.55)
							float cosTheta = dot(rayDir, lDir);
							float g = 0.55;
							float phase = (1.0 - g * g) / pow(max(1.0 + g * g - 2.0 * g * cosTheta, 0.15), 1.5);
							stepLight += volLightColorStr[l].rgb * (att * att * phase * volLightColorStr[l].w * 0.012);
						}
					}
					if (sunDirColor.w > 0.001)
					{
						float cosSun = dot(rayDir, sunDirColor.xyz);
						float gS = 0.68;
						float sunPhase = (1.0 - gS * gS) / pow(max(1.0 + gS * gS - 2.0 * gS * cosSun, 0.12), 1.5);
						stepLight += vec3(1.0, 0.90, 0.72) * (sunPhase * sunDirColor.w * 0.0035);
					}
					scatter += stepLight * turb * (stepLen / 120.0);
				}
				return baseColor + min(scatter * effectStrengths.x, vec3(0.32));
			}

			vec3 applySSGI(vec2 uv, vec3 baseColor, vec3 worldPos, vec3 worldNormal, float depth)
			{
				if (effectStrengths.y <= 0.001 || depth <= 0.105 || depth >= 0.9995) return baseColor;
				vec2 px = SourceSize.xy;
				vec2 lo = px * 0.5, hi = vec2(1.0) - px * 0.5;
				float ign = fract(52.9829189 * fract(dot(gl_FragCoord.xy, vec2(0.06711056, 0.00583715))));
				float baseAngle = ign * 6.2831853;
				vec3 bounce = vec3(0.0);
				float weightSum = 0.0;
				const int rays = 6;
				const int steps = 3;
				for (int r = 0; r < rays; ++r)
				{
					float ang = baseAngle + float(r) * (6.2831853 / float(rays));
					vec2 dir = vec2(cos(ang), sin(ang));
					for (int s = 1; s <= steps; ++s)
					{
						float rad = float(s) * float(s) * 9.0;
						vec2 suv = clamp(uv + dir * rad * px, lo, hi);
						float sd = sceneDepth(ivec2(suv * SourceSize.zw));
						if (sd <= 0.105 || sd >= 0.9995) continue;
						vec3 sp = reconstructWorldPos(suv, sd);
						vec3 diff = sp - worldPos;
						float dist = length(diff);
						if (dist < 4.0 || dist > 380.0) continue;
						float ndotl = dot(worldNormal, diff / dist);
						if (ndotl <= 0.05) continue;
						vec3 sampleCol = texture(texSampler, suv).rgb;
						float att = (1.0 - smoothstep(40.0, 380.0, dist)) * ndotl;
						bounce += sampleCol * att;
						weightSum += 1.0;
					}
				}
				if (weightSum > 0.5)
				{
					vec3 gi = (bounce / float(rays * steps)) * 0.55 * effectStrengths.y;
					return baseColor + min(gi * (0.35 + baseColor), vec3(0.28));
				}
				return baseColor;
			}

			vec3 applySSR(vec2 uv, vec3 baseColor, vec3 worldPos, vec3 worldNormal, float depth)
			{
				if (effectStrengths.z <= 0.001 || depth <= 0.105 || depth >= 0.9995) return baseColor;
				vec3 viewDir = normalize(worldPos - cameraPosAndTime.xyz);
				float ndotv = clamp(dot(-viewDir, worldNormal), 0.0, 1.0);
				// Schlick Fresnel + stronger reflection on flat/wet floors and metallic grazing angles.
				float fresnel = pow(1.0 - ndotv, 4.0);
				float floorMask = smoothstep(0.65, 0.95, worldNormal.z) * 0.22;
				float reflStrength = clamp((fresnel * 0.45 + floorMask) * effectStrengths.z, 0.0, 0.42);
				if (reflStrength < 0.02) return baseColor;
				vec3 reflDir = reflect(viewDir, worldNormal);
				float ign = fract(52.9829189 * fract(dot(gl_FragCoord.xy, vec2(0.06711056, 0.00583715))));
				const int steps = 10;
				float stepSize = 26.0;
				for (int i = 1; i <= steps; ++i)
				{
					vec3 marchPos = worldPos + reflDir * ((float(i) + ign * 0.5) * stepSize);
					vec4 clip = viewProj * vec4(marchPos, 1.0);
					if (clip.w <= 1e-4) break;
					vec3 ndc = clip.xyz / clip.w;
					vec2 suv = ndc.xy * 0.5 + 0.5;
					if (suv.x < 0.02 || suv.x > 0.98 || suv.y < 0.02 || suv.y > 0.98) break;
					float marchDepth = 0.1 + 0.9 * ndc.z;
					float sd = sceneDepth(ivec2(suv * SourceSize.zw));
					float thickness = marchDepth - sd;
					if (thickness > 0.0001 && thickness < 0.018 && sd > 0.105 && sd < 0.9995)
					{
						vec2 edgeFade = smoothstep(vec2(0.02), vec2(0.14), suv) * smoothstep(vec2(0.02), vec2(0.14), vec2(1.0) - suv);
						vec3 reflCol = texture(texSampler, suv).rgb;
						float fade = edgeFade.x * edgeFade.y * (1.0 - float(i) / float(steps + 1));
						return mix(baseColor, baseColor + reflCol * 0.65, reflStrength * fade);
					}
					stepSize *= 1.18;
				}
				return baseColor;
			}

			vec3 rcasSharpen(vec2 uv, float strength)
			{
				vec2 fullPx = 1.0 / max(vec2(textureSize(texSampler, 0)), vec2(1.0));
				vec2 lo = fullPx * 0.5, hi = vec2(1.0) - fullPx * 0.5;
				vec3 c = texture(texSampler, clamp(uv, lo, hi)).rgb;
				vec3 n = texture(texSampler, clamp(uv + vec2(0.0, -fullPx.y), lo, hi)).rgb;
				vec3 s = texture(texSampler, clamp(uv + vec2(0.0,  fullPx.y), lo, hi)).rgb;
				vec3 e = texture(texSampler, clamp(uv + vec2( fullPx.x, 0.0), lo, hi)).rgb;
				vec3 w = texture(texSampler, clamp(uv + vec2(-fullPx.x, 0.0), lo, hi)).rgb;
				vec3 mn = min(c, min(min(n, s), min(e, w)));
				vec3 mx = max(c, max(max(n, s), max(e, w)));
				float cL = dot(c, vec3(0.299, 0.587, 0.114));
				float nL = dot(n, vec3(0.299, 0.587, 0.114));
				float sL = dot(s, vec3(0.299, 0.587, 0.114));
				float eL = dot(e, vec3(0.299, 0.587, 0.114));
				float wL = dot(w, vec3(0.299, 0.587, 0.114));
				float minL = min(cL, min(min(nL, sL), min(eL, wL)));
				float maxL = max(cL, max(max(nL, sL), max(eL, wL)));
				float amp = clamp(min(minL, 2.0 - maxL) / max(maxL, 1e-4), 0.0, 1.0);
				float wSharp = -strength * 0.25 * sqrt(amp);
				vec3 sharp = (c + (n + s + e + w) * wSharp) / max(1.0 + 4.0 * wSharp, 1e-4);
				return clamp(sharp, mn, mx);
			}

			void main()
			{
				vec3 coord = vec3(texCoord, 1.0);
				vec2 sampleCoord = vec2(dot(TextureRow0.xyz, coord), dot(TextureRow1.xyz, coord));
                if(Underwater.y>0.0) {
                    // Visible refraction scaled to viewport height, independent of render scaling. Fade at HUD
                    // edges, and disable while menus are open. No extra pass.
                    vec2 edge=smoothstep(vec2(.08),vec2(.22),texCoord)*smoothstep(vec2(.08),vec2(.22),vec2(1)-texCoord);
                    float mask=edge.x*edge.y*Underwater.y;
                    float t=Underwater.x;
                    vec2 ripple=vec2(sin(texCoord.y*23.0+t*1.3)+.35*sin(texCoord.y*47.0-t*.7),
                                     sin(texCoord.x*19.0-t*1.1)+.3*sin(texCoord.x*41.0+t*.9));
                    sampleCoord=clamp(sampleCoord+ripple*SourceSize.xy*(SourceSize.w/1080.0)*6.0*mask,SourceSize.xy*.5,vec2(1)-SourceSize.xy*.5);
                }
				vec3 color = (TaaBlend < -0.001)
					? rcasSharpen(sampleCoord, -TaaBlend)
					: (Upscale != 0 ? upscaleSGSR(sampleCoord) : adaptiveSharpen(sampleCoord));
				if (TaaBlend >= -0.001)
					color = applySmaa(sampleCoord, color);
				if (effectStrengths.x > 0.001 || effectStrengths.y > 0.001 || effectStrengths.z > 0.001)
				{
					float fxDepth = sceneDepth(ivec2(sampleCoord * SourceSize.zw));
					vec3 fxWorldPos = reconstructWorldPos(sampleCoord, fxDepth);
					vec3 fxNormal = normalize(cross(dFdx(fxWorldPos), dFdy(fxWorldPos)) + vec3(0.0, 0.0, 1e-5));
					if (dot(fxNormal, cameraPosAndTime.xyz - fxWorldPos) < 0.0) fxNormal = -fxNormal;
					color = applySSGI(sampleCoord, color, fxWorldPos, fxNormal, fxDepth);
					color = applySSR(sampleCoord, color, fxWorldPos, fxNormal, fxDepth);
					color = applyVolumetricFog(sampleCoord, color, fxWorldPos, fxDepth);
				}
				if (TaaBlend > 0.001)
				{
					// Depth-reprojected TAAU with YCoCg 3x3 variance clipping.
					vec2 px = SourceSize.xy;
					vec2 lo = px * 0.5, hi = vec2(1.0) - px * 0.5;
					float depth = sceneDepth(ivec2(sampleCoord * SourceSize.zw));
					vec4 clipPos = vec4(sampleCoord * 2.0 - 1.0, depth, 1.0);
					vec4 prevClip = reprojectMatrix * clipPos;
					vec2 prevUV = prevClip.w > 1e-5 ? ((prevClip.xy / prevClip.w) * 0.5 + 0.5) : sampleCoord;
					bool validPrev = prevClip.w > 1e-5 && prevUV.x >= 0.0 && prevUV.x <= 1.0 && prevUV.y >= 0.0 && prevUV.y <= 1.0;
					if (validPrev)
					{
						vec3 m1 = vec3(0.0), m2 = vec3(0.0);
						for (int dy = -1; dy <= 1; ++dy)
						{
							for (int dx = -1; dx <= 1; ++dx)
							{
								vec3 s = (dx == 0 && dy == 0) ? color : texture(texSampler, clamp(sampleCoord + vec2(dx, dy) * px, lo, hi)).rgb;
								// RGB -> YCoCg for tighter perceptual variance bounds
								vec3 ycc = vec3(0.25 * s.r + 0.5 * s.g + 0.25 * s.b, 0.5 * s.r - 0.5 * s.b, -0.25 * s.r + 0.5 * s.g - 0.25 * s.b);
								m1 += ycc;
								m2 += ycc * ycc;
							}
						}
						vec3 mean = m1 * (1.0 / 9.0);
						vec3 stddev = sqrt(max(m2 * (1.0 / 9.0) - mean * mean, vec3(0.0)));
						vec3 minYcc = mean - stddev * 1.25;
						vec3 maxYcc = mean + stddev * 1.25;
						vec3 rawHist = texture(taaHistory, clamp(prevUV, lo, hi)).rgb;
						vec3 histYcc = vec3(0.25 * rawHist.r + 0.5 * rawHist.g + 0.25 * rawHist.b, 0.5 * rawHist.r - 0.5 * rawHist.b, -0.25 * rawHist.r + 0.5 * rawHist.g - 0.25 * rawHist.b);
						histYcc = clamp(histYcc, minYcc, maxYcc);
						vec3 hist = clamp(vec3(histYcc.x + histYcc.y - histYcc.z, histYcc.x + histYcc.z, histYcc.x - histYcc.y - histYcc.z), vec3(0.0), vec3(64.0));
						float velPx = length((prevUV - sampleCoord) * SourceSize.zw);
						float velWeight = 1.0 - smoothstep(1.5, 16.0, velPx) * 0.55;
						float taaW = clamp(TaaBlend * velWeight, 0.0, 0.75);
						color = mix(color, hist, taaW);
					}
				}
				#ifdef AMBIENT_OCCLUSION
				color *= ambientVisibility(sampleCoord);
				#endif
				if (Underwater.w > 0.001)
					color += screenSpaceGodRays(sampleCoord, Underwater.w);
				if (Underwater.y > 0.001)
				{
					float ct = Underwater.x;
					float caust = sin(texCoord.x * 26.0 + ct * 2.1 + sin(texCoord.y * 19.0 - ct * 1.6))
					            * sin(texCoord.y * 22.0 - ct * 1.9 + cos(texCoord.x * 17.0 + ct * 1.3));
					float shimmer = pow(clamp(0.5 + 0.5 * caust, 0.0, 1.0), 3.0);
					color += vec3(0.05, 0.14, 0.17) * (shimmer * Underwater.y * 0.42);
				}
				color = gammaCorrect(colorCorrect(color));
				if (Underwater.z > 0.001)
				{
					vec3 lin = pow(max(color, vec3(0.0)), vec3(2.2));
					vec3 mapped = pow(acesFilmic(lin * 1.24), vec3(1.0 / 2.2));
					// Preserve dark dungeon shadows from ACES toe-crush while keeping filmic midtone/highlight rolloff.
					float luma = dot(color, vec3(0.2126, 0.7152, 0.0722));
					float toeKeep = smoothstep(0.06, 0.32, luma);
					color = mix(color, mapped, clamp(Underwater.z, 0.0, 1.0) * mix(0.25, 1.0, toeKeep));
					float vig = 1.0 - smoothstep(0.62, 1.38, length((texCoord - 0.5) * vec2(1.12, 1.0))) * (0.09 * clamp(Underwater.z, 0.0, 1.0));
					color *= vig;
				}
				color = liftShadows(color);
			#if defined(HDR_MODE)
				outColor = vec4(linearHdr(color), 1.0f);
			#else
				outColor = vec4(dither(color), 1.0f);
			#endif
			}
		)";
	}
	else if (filename == "shaders/BloomExtract.frag")
	{
		return R"(
			layout(push_constant) uniform BloomPushConstants
			{
				float SampleWeights0;
				float SampleWeights1;
				float SampleWeights2;
				float SampleWeights3;
				float SampleWeights4;
				float SampleWeights5;
				float SampleWeights6;
				float SampleWeights7;
				float Intensity;
				float Threshold;
			};

			layout(binding = 0) uniform sampler2D texSampler;
			layout(location = 0) in vec2 texCoord;
			layout(location = 0) out vec4 outColor;

			void main()
			{
				vec3 c = texture(texSampler, texCoord).rgb;
				float br = max(c.r, max(c.g, c.b));
				float mn = min(c.r, min(c.g, c.b));
				float sat = (br - mn) / max(br, 0.001);
				float effThreshold = Threshold * mix(1.04, 0.80, sat);
				float knee = max(effThreshold * 0.38, 0.001);
				float soft = clamp(br - effThreshold + knee, 0.0, 2.0 * knee);
				soft = (soft * soft) / (4.0 * knee);
				float contrib = max(soft, br - effThreshold) / max(br, 0.0001);
				float satBoost = mix(0.85, 1.55, sat);
				outColor = vec4(c * contrib * Intensity * satBoost, 0.0);
			}
		)";
	}
	else if (filename == "shaders/BloomCombine.frag")
	{
		return R"(
			layout(push_constant) uniform BloomPushConstants
			{
				float SampleWeights0;
				float SampleWeights1;
				float SampleWeights2;
				float SampleWeights3;
				float SampleWeights4;
				float SampleWeights5;
				float SampleWeights6;
				float SampleWeights7;
				float Intensity;
				float Threshold;
			};

			layout(binding = 0) uniform sampler2D texSampler;
			layout(location = 0) in vec2 texCoord;
			layout(location = 0) out vec4 outColor;

			void main()
			{
				outColor = texture(texSampler, texCoord);
			}
		)";
	}
	else if (filename == "shaders/Blur.frag")
	{
		return R"(
			layout(push_constant) uniform BloomPushConstants
			{
				float SampleWeights0;
				float SampleWeights1;
				float SampleWeights2;
				float SampleWeights3;
				float SampleWeights4;
				float SampleWeights5;
				float SampleWeights6;
				float SampleWeights7;
				float Intensity;
				float Threshold;
			};

			layout(binding = 0) uniform sampler2D texSampler;
			layout(location = 0) in vec2 texCoord;
			layout(location = 0) out vec4 outColor;

			void main()
			{
			#if defined(BLUR_HORIZONTAL)
				outColor =
					textureOffset(texSampler, texCoord, ivec2( 0, 0)) * SampleWeights0 +
					textureOffset(texSampler, texCoord, ivec2( 1, 0)) * SampleWeights1 +
					textureOffset(texSampler, texCoord, ivec2(-1, 0)) * SampleWeights2 +
					textureOffset(texSampler, texCoord, ivec2( 2, 0)) * SampleWeights3 +
					textureOffset(texSampler, texCoord, ivec2(-2, 0)) * SampleWeights4 +
					textureOffset(texSampler, texCoord, ivec2( 3, 0)) * SampleWeights5 +
					textureOffset(texSampler, texCoord, ivec2(-3, 0)) * SampleWeights6;
			#else
				outColor =
					textureOffset(texSampler, texCoord, ivec2(0, 0)) * SampleWeights0 +
					textureOffset(texSampler, texCoord, ivec2(0, 1)) * SampleWeights1 +
					textureOffset(texSampler, texCoord, ivec2(0,-1)) * SampleWeights2 +
					textureOffset(texSampler, texCoord, ivec2(0, 2)) * SampleWeights3 +
					textureOffset(texSampler, texCoord, ivec2(0,-2)) * SampleWeights4 +
					textureOffset(texSampler, texCoord, ivec2(0, 3)) * SampleWeights5 +
					textureOffset(texSampler, texCoord, ivec2(0,-3)) * SampleWeights6;
			#endif
			}
		)";
	}
	else if (filename == "shaders/Sgsr2Resolve.frag")
	{
		return R"(
			layout(push_constant) uniform PresentPushConstants
			{
				float Contrast;
				float Saturation;
				float Brightness;
				float HdrScale;
				vec4 GammaCorrection;
				vec4 TextureRow0;
				vec4 TextureRow1;
				vec4 SourceSize;
				int Upscale;
				float AdaptiveSharpness;
				float ShadowLift;
				float AmbientOcclusion;
				int AmbientSamples;
				float TaaBlend;
				float SmaaStrength;
				int HalfResAo;
				vec4 Underwater;
			};

			layout(binding = 0) uniform sampler2D texSampler;
			layout(binding = 1) uniform sampler2D texDither;
			#ifdef DEPTH_MULTISAMPLED
			layout(binding = 2) uniform sampler2DMS texDepth;
			#else
			layout(binding = 2) uniform sampler2D texDepth;
			#endif
			layout(binding = 3) uniform sampler2D taaHistory;
			layout(binding = 4) uniform sampler2D texAo;
			layout(std140, binding = 5) uniform PresentEffectsUBO
			{
				mat4 reprojectMatrix;
				mat4 invViewProj;
				mat4 viewProj;
				vec4 cameraPosAndTime;
				vec4 effectStrengths;
				vec4 volLightPosRadius[8];
				vec4 volLightColorStr[8];
				vec4 sunDirColor;
				vec4 jitterAndMeta;
				vec4 actorBox[16];
				vec4 actorVelDepth[16];
			};
			layout(location = 0) in vec2 texCoord;
			layout(location = 0) out vec4 outColor;
		)" + std::string(SGSRShader) + R"(
			float sceneDepth(ivec2 pixel)
			{
				#ifdef DEPTH_MULTISAMPLED
				pixel = clamp(pixel, ivec2(0), textureSize(texDepth) - ivec2(1));
				#else
				pixel = clamp(pixel, ivec2(0), textureSize(texDepth, 0) - ivec2(1));
				#endif
				return texelFetch(texDepth, pixel, 0).r;
			}

			float viewDistance(float depth)
			{
				return 1.0 / max(1.0000305 - (depth - 0.1) / 0.9, 0.000031);
			}

			vec3 rgbToYCoCg(vec3 c)
			{
				return vec3(
					 0.25 * c.r + 0.5 * c.g + 0.25 * c.b,
					 0.50 * c.r             - 0.50 * c.b,
					-0.25 * c.r + 0.5 * c.g - 0.25 * c.b
				);
			}

			vec3 yCoCgToRgb(vec3 y)
			{
				return clamp(vec3(
					y.x + y.y - y.z,
					y.x       + y.z,
					y.x - y.y - y.z
				), vec3(0.0), vec3(64.0));
			}

			// 5-tap Catmull-Rom bicubic filter for sharp multi-frame temporal history sampling.
			vec3 sampleHistoryCatmullRom(vec2 uv)
			{
				vec2 texSize = vec2(textureSize(taaHistory, 0));
				vec2 invSize = 1.0 / max(texSize, vec2(1.0));
				vec2 samplePos = uv * texSize;
				vec2 texPos1 = floor(samplePos - 0.5) + 0.5;
				vec2 f = samplePos - texPos1;
				vec2 w0 = f * (-0.5 + f * (1.0 - 0.5 * f));
				vec2 w1 = 1.0 + f * f * (-2.5 + 1.5 * f);
				vec2 w2 = f * (0.5 + f * (2.0 - 1.5 * f));
				vec2 w3 = f * f * (-0.5 + 0.5 * f);
				vec2 w12 = w1 + w2;
				vec2 offset12 = w2 / max(w12, vec2(1e-5));
				vec2 texPos0 = clamp((texPos1 - 1.0) * invSize, invSize * 0.5, vec2(1.0) - invSize * 0.5);
				vec2 texPos3 = clamp((texPos1 + 2.0) * invSize, invSize * 0.5, vec2(1.0) - invSize * 0.5);
				vec2 texPos12 = clamp((texPos1 + offset12) * invSize, invSize * 0.5, vec2(1.0) - invSize * 0.5);
				vec3 result = vec3(0.0);
				result += texture(taaHistory, vec2(texPos12.x, texPos0.y)).rgb * (w12.x * w0.y);
				result += texture(taaHistory, vec2(texPos0.x, texPos12.y)).rgb * (w0.x * w12.y);
				result += texture(taaHistory, vec2(texPos12.x, texPos12.y)).rgb * (w12.x * w12.y);
				result += texture(taaHistory, vec2(texPos3.x, texPos12.y)).rgb * (w3.x * w12.y);
				result += texture(taaHistory, vec2(texPos12.x, texPos3.y)).rgb * (w12.x * w3.y);
				float weightSum = w12.x * w0.y + w0.x * w12.y + w12.x * w12.y + w3.x * w12.y + w12.x * w3.y;
				return max(result / max(weightSum, 1e-5), vec3(0.0));
			}

			void main()
			{
				vec2 px = SourceSize.xy;
				vec2 lo = px * 0.5, hi = vec2(1.0) - px * 0.5;
				vec2 unjitteredUV = clamp(texCoord - jitterAndMeta.xy, lo, hi);
				vec3 curr = Upscale != 0 ? upscaleSGSR(unjitteredUV) : texture(texSampler, unjitteredUV).rgb;

				// 3x3 closest-depth dilation so silhouette edges reproject with foreground velocity.
				ivec2 centerPx = ivec2(texCoord * SourceSize.zw);
				float bestDepth = sceneDepth(centerPx);
				ivec2 bestOffset = ivec2(0);
				for (int dy = -1; dy <= 1; ++dy)
				{
					for (int dx = -1; dx <= 1; ++dx)
					{
						if (dx == 0 && dy == 0) continue;
						float d = sceneDepth(centerPx + ivec2(dx, dy));
						if (d < bestDepth)
						{
							bestDepth = d;
							bestOffset = ivec2(dx, dy);
						}
					}
				}
				float currDist = viewDistance(bestDepth);
				if (jitterAndMeta.w < 0.5 || TaaBlend <= 0.001)
				{
					outColor = vec4(curr, currDist);
					return;
				}

				vec2 bestUV = clamp(texCoord + vec2(bestOffset) * px, lo, hi);
				float ndcZ = clamp((bestDepth - 0.1) / 0.9, 0.0, 1.0);
				vec4 prevClip = reprojectMatrix * vec4(bestUV * 2.0 - 1.0, ndcZ, 1.0);
				vec2 prevUV = prevClip.w > 1e-5 ? ((prevClip.xy / prevClip.w) * 0.5 + 0.5) : texCoord;
				bool validPrev = prevClip.w > 1e-5 && prevUV.x >= 0.0 && prevUV.x <= 1.0 && prevUV.y >= 0.0 && prevUV.y <= 1.0;

				// Per-actor screen-space motion vector override for moving Vikings, Ragnar, and weapons.
				bool isDynamic = false;
				int actorCount = int(jitterAndMeta.z + 0.5);
				for (int i = 0; i < 16; ++i)
				{
					if (i >= actorCount) break;
					vec4 box = actorBox[i];
					if (texCoord.x >= box.x && texCoord.x <= box.z && texCoord.y >= box.y && texCoord.y <= box.w)
					{
						vec4 vd = actorVelDepth[i];
						if (currDist >= vd.z && currDist <= vd.w)
						{
							prevUV = texCoord + vd.xy;
							validPrev = prevUV.x >= 0.0 && prevUV.x <= 1.0 && prevUV.y >= 0.0 && prevUV.y <= 1.0;
							isDynamic = true;
							break;
						}
					}
				}

				if (!validPrev)
				{
					outColor = vec4(curr, currDist);
					return;
				}

				// YCoCg 3x3 neighborhood variance bounds from current source frame.
				vec3 m1 = vec3(0.0), m2 = vec3(0.0);
				for (int dy = -1; dy <= 1; ++dy)
				{
					for (int dx = -1; dx <= 1; ++dx)
					{
						vec3 s = (dx == 0 && dy == 0) ? curr : texture(texSampler, clamp(unjitteredUV + vec2(dx, dy) * px, lo, hi)).rgb;
						vec3 ycc = rgbToYCoCg(s);
						m1 += ycc;
						m2 += ycc * ycc;
					}
				}
				vec3 mean = m1 * (1.0 / 9.0);
				vec3 stddev = sqrt(max(m2 * (1.0 / 9.0) - mean * mean, vec3(0.0)));
				float velPx = length((prevUV - texCoord) * vec2(textureSize(taaHistory, 0)));
				float sigma = isDynamic ? 0.78 : mix(1.25, 0.85, smoothstep(1.0, 12.0, velPx));
				vec3 minYcc = mean - stddev * sigma;
				vec3 maxYcc = mean + stddev * sigma;

				vec3 rawHist = sampleHistoryCatmullRom(prevUV);
				vec3 histYcc = clamp(rgbToYCoCg(rawHist), minYcc, maxYcc);
				vec3 hist = yCoCgToRgb(histYcc);

				// Linearized depth disocclusion rejection (eliminates ghosting behind moving silhouettes).
				float prevDist = texture(taaHistory, clamp(prevUV, vec2(0.001), vec2(0.999))).a;
				float relDepthDiff = abs(currDist - prevDist) / max(currDist, 1.0);
				float disocc = (prevDist > 0.5) ? (1.0 - smoothstep(0.06, 0.18, relDepthDiff)) : 0.0;
				float velWeight = 1.0 - smoothstep(1.5, 20.0, velPx) * 0.50;
				float maxAlpha = isDynamic ? 0.52 : 0.84;
				float alpha = clamp(TaaBlend * disocc * velWeight, 0.0, maxAlpha);
				outColor = vec4(mix(curr, hist, alpha), currDist);
			}
		)";
	}

	return {};
}
