// -----------------------------------------------
//  ES1Renderer.m
//
// Written by Ed Zavada, 2010-2012
// Copyright (c) 2012, Dream Rock Studios, LLC
// All Rights Reserved Worldwide
//
// Permission is hereby granted, free of charge, to any person obtaining a
// copy of this software and associated documentation files (the
// "Software"), to deal in the Software without restriction, including
// without limitation the rights to use, copy, modify, merge, publish,
// distribute, sublicense, and/or sell copies of the Software, and to permit
// persons to whom the Software is furnished to do so, subject to the
// following conditions:
//
// The above copyright notice and this permission notice shall be included
// in all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS
// OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
// MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN
// NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM,
// DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR
// OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE
// USE OR OTHER DEALINGS IN THE SOFTWARE.
//
// -----------------------------------------------


#include "pdg_project.h"

#import "ES1Renderer.h"

#include "pdg-lib.h"
#ifdef PDG_COMPILING_FOR_JAVASCRIPT
  #include "pdg_jsc_ios.h"
#endif
#import "pdg-main.h"

EAGLContext* gCurrContext;

@implementation ES1Renderer

// Create an ES 1.1 context
- (id) init
{
	if ((self = [super init]))
	{
		context = [[EAGLContext alloc] initWithAPI:kEAGLRenderingAPIOpenGLES1];
        
        if (!context || ![EAGLContext setCurrentContext:context])
		{
            [self release];
            return nil;
        }
		
		// Create default framebuffer object. The backing will be allocated for the current layer in -resizeFromLayer
		glGenFramebuffersOES(1, &defaultFramebuffer);
		glGenRenderbuffersOES(1, &colorRenderbuffer);
		glBindFramebufferOES(GL_FRAMEBUFFER_OES, defaultFramebuffer);
		glBindRenderbufferOES(GL_RENDERBUFFER_OES, colorRenderbuffer);
		glFramebufferRenderbufferOES(GL_FRAMEBUFFER_OES, GL_COLOR_ATTACHMENT0_OES, GL_RENDERBUFFER_OES, colorRenderbuffer);
	}
	
	return self;
}

- (void) render
{
    if (backingWidth <= 0 || backingHeight <= 0) return;
    [EAGLContext setCurrentContext:context];
    glBindFramebufferOES(GL_FRAMEBUFFER_OES, defaultFramebuffer);
    glBindRenderbufferOES(GL_RENDERBUFFER_OES, colorRenderbuffer);
    gCurrContext = context;
	
	if (pdg_LibNeedsInit()) {
      #ifndef PDG_COMPILING_FOR_JAVASCRIPT
		pdg::main_init(pdg_LibGetArgc(), pdg_LibGetArgv(), false);
      #else
        pdg_LibInit();
        JSC_IOS_Start(pdg_LibGetArgc(), pdg_LibGetArgv());
        pdg::main_setTargetFPS(30); // hardcoded for now, see EAGLView.mm
      #endif
	}

    pdg_LibIdle();
  #ifdef PDG_COMPILING_FOR_JAVASCRIPT
    JSC_IOS_Idle();
  #endif

}

- (BOOL) resizeFromLayer:(CAEAGLLayer *)layer
{	
	[EAGLContext setCurrentContext:context];
    GLint previousFramebuffer, previousRenderbuffer;
    glGetIntegerv(GL_FRAMEBUFFER_BINDING_OES, &previousFramebuffer);
    glGetIntegerv(GL_RENDERBUFFER_BINDING_OES, &previousRenderbuffer);
	glBindFramebufferOES(GL_FRAMEBUFFER_OES, defaultFramebuffer);
	// Allocate color buffer backing based on the current layer size
    glBindRenderbufferOES(GL_RENDERBUFFER_OES, colorRenderbuffer);
    [context renderbufferStorage:GL_RENDERBUFFER_OES fromDrawable:layer];
	glGetRenderbufferParameterivOES(GL_RENDERBUFFER_OES, GL_RENDERBUFFER_WIDTH_OES, &backingWidth);
    glGetRenderbufferParameterivOES(GL_RENDERBUFFER_OES, GL_RENDERBUFFER_HEIGHT_OES, &backingHeight);
	
    GLenum status = glCheckFramebufferStatusOES(GL_FRAMEBUFFER_OES);
    glBindFramebufferOES(GL_FRAMEBUFFER_OES, previousFramebuffer);
    glBindRenderbufferOES(GL_RENDERBUFFER_OES, previousRenderbuffer);
    if (status != GL_FRAMEBUFFER_COMPLETE_OES)
	{
		NSLog(@"Failed to make complete framebuffer object %x", status);
        return NO;
    }
    
    return YES;
}

- (CGSize) drawableSize { return CGSizeMake(backingWidth, backingHeight); }

- (void) presentCanvasTexture:(GLuint)texture layout:(PDGIOSCanvasLayout)layout
{
    if (layout.width <= 0 || layout.height <= 0) return;
    [EAGLContext setCurrentContext:context];
    // Preserve drawing state: timer callbacks may draw between display frames.
    GLint framebuffer, renderbuffer, viewport[4], matrixMode, binding, environment;
    GLint activeTexture, clientTexture, arrayBuffer;
    GLfloat color[4], clearColor[4];
    glGetIntegerv(GL_FRAMEBUFFER_BINDING_OES, &framebuffer);
    glGetIntegerv(GL_RENDERBUFFER_BINDING_OES, &renderbuffer);
    glGetIntegerv(GL_VIEWPORT, viewport);
    glGetIntegerv(GL_MATRIX_MODE, &matrixMode);
    glGetIntegerv(GL_ACTIVE_TEXTURE, &activeTexture);
    glGetIntegerv(GL_CLIENT_ACTIVE_TEXTURE, &clientTexture);
    glActiveTexture(GL_TEXTURE0); glClientActiveTexture(GL_TEXTURE0);
    glGetIntegerv(GL_TEXTURE_BINDING_2D, &binding);
    glGetTexEnviv(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, &environment);
    glGetIntegerv(GL_ARRAY_BUFFER_BINDING, &arrayBuffer);
    glGetFloatv(GL_CURRENT_COLOR, color);
    glGetFloatv(GL_COLOR_CLEAR_VALUE, clearColor);
    const GLenum capabilities[] = {GL_BLEND, GL_DEPTH_TEST, GL_SCISSOR_TEST, GL_CULL_FACE,
        GL_LIGHTING, GL_ALPHA_TEST, GL_FOG, GL_TEXTURE_2D};
    GLboolean enabled[sizeof(capabilities) / sizeof(capabilities[0])];
    for (unsigned i = 0; i < sizeof(enabled); ++i) {
        enabled[i] = glIsEnabled(capabilities[i]); glDisable(capabilities[i]);
    }
    const GLenum arrays[] = {GL_VERTEX_ARRAY, GL_TEXTURE_COORD_ARRAY, GL_COLOR_ARRAY, GL_NORMAL_ARRAY};
    GLboolean arrayEnabled[4];
    for (unsigned i = 0; i < 4; ++i) { arrayEnabled[i] = glIsEnabled(arrays[i]); glDisableClientState(arrays[i]); }
    GLint vertexSize, vertexType, vertexStride, vertexBuffer, texSize, texType, texStride, texBuffer;
    GLvoid *vertexPointer, *texPointer;
    glGetIntegerv(GL_VERTEX_ARRAY_SIZE, &vertexSize); glGetIntegerv(GL_VERTEX_ARRAY_TYPE, &vertexType);
    glGetIntegerv(GL_VERTEX_ARRAY_STRIDE, &vertexStride); glGetIntegerv(GL_VERTEX_ARRAY_BUFFER_BINDING, &vertexBuffer);
    glGetPointerv(GL_VERTEX_ARRAY_POINTER, &vertexPointer);
    glGetIntegerv(GL_TEXTURE_COORD_ARRAY_SIZE, &texSize); glGetIntegerv(GL_TEXTURE_COORD_ARRAY_TYPE, &texType);
    glGetIntegerv(GL_TEXTURE_COORD_ARRAY_STRIDE, &texStride); glGetIntegerv(GL_TEXTURE_COORD_ARRAY_BUFFER_BINDING, &texBuffer);
    glGetPointerv(GL_TEXTURE_COORD_ARRAY_POINTER, &texPointer);
    glMatrixMode(GL_PROJECTION); glPushMatrix(); glLoadIdentity();
    glMatrixMode(GL_MODELVIEW); glPushMatrix(); glLoadIdentity();
    glMatrixMode(GL_TEXTURE); glPushMatrix(); glLoadIdentity();

    glBindFramebufferOES(GL_FRAMEBUFFER_OES, defaultFramebuffer);
    glBindRenderbufferOES(GL_RENDERBUFFER_OES, colorRenderbuffer);
    glClearColor(0, 0, 0, 1); glClear(GL_COLOR_BUFFER_BIT);
    glViewport(layout.x, backingHeight - layout.y - layout.height, layout.width, layout.height);
    const GLfloat vertices[] = {-1,-1, 1,-1, -1,1, 1,1};
    const GLfloat upright[] = {0,0, 1,0, 0,1, 1,1};
    const GLfloat clockwise[] = {1,0, 1,1, 0,0, 0,1};
    glEnable(GL_TEXTURE_2D); glBindTexture(GL_TEXTURE_2D, texture);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glEnableClientState(GL_VERTEX_ARRAY); glEnableClientState(GL_TEXTURE_COORD_ARRAY);
    glVertexPointer(2, GL_FLOAT, 0, vertices);
    glTexCoordPointer(2, GL_FLOAT, 0, layout.rotated ? clockwise : upright);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    [context presentRenderbuffer:GL_RENDERBUFFER_OES];

    glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer); glVertexPointer(vertexSize, vertexType, vertexStride, vertexPointer);
    glBindBuffer(GL_ARRAY_BUFFER, texBuffer); glTexCoordPointer(texSize, texType, texStride, texPointer);
    glBindBuffer(GL_ARRAY_BUFFER, arrayBuffer);
    for (unsigned i = 0; i < 4; ++i) {
        if (arrayEnabled[i]) glEnableClientState(arrays[i]); else glDisableClientState(arrays[i]);
    }
    glMatrixMode(GL_TEXTURE); glPopMatrix(); glMatrixMode(GL_MODELVIEW); glPopMatrix();
    glMatrixMode(GL_PROJECTION); glPopMatrix(); glMatrixMode(matrixMode);
    glBindTexture(GL_TEXTURE_2D, binding); glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, environment);
    for (unsigned i = 0; i < sizeof(enabled); ++i) {
        if (enabled[i]) glEnable(capabilities[i]); else glDisable(capabilities[i]);
    }
    glColor4f(color[0], color[1], color[2], color[3]); glClearColor(clearColor[0], clearColor[1], clearColor[2], clearColor[3]);
    glActiveTexture(activeTexture); glClientActiveTexture(clientTexture);
    glBindFramebufferOES(GL_FRAMEBUFFER_OES, framebuffer);
    glBindRenderbufferOES(GL_RENDERBUFFER_OES, renderbuffer);
    glViewport(viewport[0], viewport[1], viewport[2], viewport[3]);
}

- (void) dealloc
{
	// Tear down GL
	if (defaultFramebuffer)
	{
		glDeleteFramebuffersOES(1, &defaultFramebuffer);
		defaultFramebuffer = 0;
	}

	if (colorRenderbuffer)
	{
		glDeleteRenderbuffersOES(1, &colorRenderbuffer);
		colorRenderbuffer = 0;
	}
	
	// Tear down context
	if ([EAGLContext currentContext] == context)
        [EAGLContext setCurrentContext:nil];
	
	[context release];
	context = nil;
	
	[super dealloc];
}

@end
