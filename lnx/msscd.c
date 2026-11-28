//############################################################################
//##                                                                        ##
//##  Miles Sound System                                                    ##
//##                                                                        ##
//##  MSSCD.C: Red Book CD-audio support for mss                           ##
//##                                                                        ##
//##  16-bit protected-mode source compatible with MSC 7.0                  ##
//##  32-bit protected-mode source compatible with MSC 9.0                  ##
//##                                                                        ##
//##  Version 1.00 of 02-Feb-96: Originally written.                        ##
//##  Version 1.01 of 11-May-97: New AIL_redbook_open_drive (Serge Plagnol) ##
//##                                                                        ##
//##  Author: Jeff Roberts                                                  ##
//##                                                                        ##
//############################################################################
//##                                                                        ##
//##  Copyright (C) RAD Game Tools, Inc.                                    ##
//##                                                                        ##
//##  Contact RAD Game Tools at 425-893-4300 for technical support.         ##
//##                                                                        ##
//############################################################################

#include "mss.h"
#include "imssapi.h"
#include <stdio.h>


#define FRAMES_TO_MS(F)	(((F) * 1000) / CD_FPS)
#define FRAMES_TO_S(F)	((F) / CD_FPS)
#define MS_TO_FRAMES(M) (((M) * CD_FPS) / 1000)

//############################################################################
//##                                                                        ##
//## Open a handle to a Red Book Device.                                    ##
//##                                                                        ##
//##    drive is the CD-ROM drive letter				    ##
//##                                                                        ##
//############################################################################

HREDBOOK AILCALL AIL_API_redbook_open_drive(S32 drive)
{
   /* OpenCD backend will implement this */
   return NULL;
}


//############################################################################
//##                                                                        ##
//## Open a handle to a Red Book Device.                                    ##
//##                                                                        ##
//##    which is the number of the CD-ROM to use (0=auto).                  ##
//##                                                                        ##
//############################################################################

HREDBOOK AILCALL AIL_API_redbook_open(U32 which)
{
  /* OpenCD backend will implement this */
  return NULL;
}


//############################################################################
//##                                                                        ##
//## Close the handle to the Red Book device (free the memory, etc).        ##
//##                                                                        ##
//############################################################################

void AILCALL AIL_API_redbook_close(HREDBOOK hand)
{
  if (hand==0)
    return;
   
  AIL_mem_free_lock(hand);
}


//############################################################################
//##                                                                        ##
//## Eject a CD from a Red Book device.                                     ##
//##                                                                        ##
//############################################################################

void AILCALL AIL_API_redbook_eject(HREDBOOK hand)
{
  if (hand==0)
    return;
   
  /* OpenCD backend will handle eject */
}


//############################################################################
//##                                                                        ##
//## Retract a CD back into a Red Book device.                              ##
//##                                                                        ##
//############################################################################

void AILCALL AIL_API_redbook_retract(HREDBOOK hand)
{
  if (hand==0)
    return;

printf("FIXME: AIL_API_redbook_retract\n");
}


//############################################################################
//##                                                                        ##
//## Returns the current status of a Red book device.  Possibilities are:   ##
//##                                                                        ##
//##    REDBOOK_ERROR     CD is a data disk or was removed or is bad.       ##
//##    REDBOOK_STOPPED   CD is stopped.                                    ##
//##    REDBOOK_PLAYING   CD is playing.                                    ##
//##    REDBOOK_PAUSED    CD is playing, but is paused.                     ##
//##                                                                        ##
//############################################################################

U32 AILCALL AIL_API_redbook_status(HREDBOOK hand)
{
  if (hand) {
    /* OpenCD backend will report status */
    return REDBOOK_STOPPED;
  }
  return(REDBOOK_ERROR);
}


//############################################################################
//##                                                                        ##
//## Return the number of tracks on the Red book device.                    ##
//##                                                                        ##
//############################################################################

U32 AILCALL AIL_API_redbook_tracks(HREDBOOK hand)
{
  if (AIL_redbook_status(hand)==REDBOOK_ERROR)
    return(0);
  
  return(0);
}


//##############################################################################
//##                                                                          ##
//## Returns the starting and ending millisec counts for the specified track. ##
//##                                                                          ##
//##############################################################################

void AILCALL AIL_API_redbook_track_info(HREDBOOK hand,U32 tracknum,U32 FAR* startmsec,U32 FAR* endmsec)
{
  if(startmsec) {
    *startmsec=0;
  }
  if(endmsec) {
    *endmsec=0;
  }
  return;
}


//############################################################################
//##                                                                        ##
//## Returns a special hashed value that will uniquely identify the CD.     ##
//##                                                                        ##
//############################################################################

static U32 stupidhash[4]={0xb16eade1L,0x471f295aL,0x38bca4d5L,0xe41926fcL};
#define rotate(val) ((((U32)(val))<<8L)|(((U32)(val))>>24L))

U32 AILCALL AIL_API_redbook_id(HREDBOOK hand)
{
  /* OpenCD backend will implement */
  return(0);
}


//############################################################################
//##                                                                        ##
//## Returns the current position of a Red book device in seconds.          ##
//##                                                                        ##
//############################################################################

U32 AILCALL AIL_API_redbook_position(HREDBOOK hand)
{
  /* OpenCD backend will implement */
  return(0);
}


//############################################################################
//##                                                                        ##
//## Returns the current track of a Red book device.                        ##
//##                                                                        ##
//############################################################################

U32 AILCALL AIL_API_redbook_track(HREDBOOK hand)
{
  /* OpenCD backend will implement */
  return(0);
}


//############################################################################
//##                                                                        ##
//## Starts a Red Book Device playing.  Returns the new Red book status.    ##
//##                                                                        ##
//##  startsec and endsec specify the starting and ending millisec count.   ##
//##                                                                        ##
//############################################################################

U32 AILCALL AIL_API_redbook_play(HREDBOOK hand,U32 startmsec, U32 endmsec)
{
  /* OpenCD backend will implement */
  return(REDBOOK_STOPPED);
}


//############################################################################
//##                                                                        ##
//## Stops a playing Red Book Device.  Returns the new Red book status.     ##
//##                                                                        ##
//############################################################################

U32 AILCALL AIL_API_redbook_stop(HREDBOOK hand)
{
  /* OpenCD backend will implement */
  return(REDBOOK_STOPPED);
}


//################################################################################
//##                                                                            ##
//## Pauses the playing of a Red Book Device.  Returns the new Red book status. ##
//##                                                                            ##
//################################################################################

U32 AILCALL AIL_API_redbook_pause(HREDBOOK hand)
{
  /* OpenCD backend will implement */
  return(REDBOOK_STOPPED);
}


//############################################################################
//##                                                                        ##
//## Resumes a paused Red Book Device.  Returns the new red book status.    ##
//##                                                                        ##
//############################################################################

U32 AILCALL AIL_API_redbook_resume(HREDBOOK hand)
{
  /* OpenCD backend will implement */
  return(REDBOOK_STOPPED);
}


//############################################################################
//##                                                                        ##
//## Gets the current volume of the CD device.  Returns 0 to 1.0.           ##
//##                                                                        ##
//############################################################################

F32 AILCALL AIL_API_redbook_volume_level(HREDBOOK hand)
{
printf("FIXME: AIL_API_redbook_volume_level\n");
  return(-1);
}

//############################################################################
//##                                                                        ##
//## Sets the current volume of the CD device.  Returns 0 to 127.           ##
//##                                                                        ##
//############################################################################

F32 AILCALL AIL_API_redbook_set_volume_level(HREDBOOK hand, F32 volume)
{
printf("FIXME: AIL_API_redbook_set_volume_level\n");
  return(AIL_redbook_volume_level(hand));
}

