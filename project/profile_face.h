// Side view: project one eye and cheek from the observed face atlas.
// Keep the front-facing atlas mapping for other camera angles.
static void profileFace(L3Rig *head,int dir){
 BrookCam*c=head->c;
 int x=head->cx,z=head->cz,y=71+head->lift;
 glBand(head,0,6,7,14,15,12,coatHead,15);
 glBand(head,6,18,14,14,12,5,coatHead,15);
 glBand(head,18,25,13,6,5,1,coatHead,15);
 L3Rig cheek=glRig(c,x+dir*5,y+2,z-8,0,0);
 glOval(&cheek,0,9,7,GL_TIP,15);
 L3Rig muzzle=glRig(c,x+dir*11,y+3,z-11,0,0);
 glBand(&muzzle,0,4,4,8,14,9,GL_TIP,15);
 glBand(&muzzle,4,8,8,3,9,2,GL_TIP,15);
 int a=x+dir*2,b=x+dir*14;
 bquad(c,bp(c,a,y+7,z-15,45,36),bp(c,b,y+7,z-14,25,36),
       bp(c,b,y+19,z-12,25,13),bp(c,a,y+19,z-15,45,13),GL_FACE,63,0);
 L3Rig nose=glRig(c,x+dir*17,y+8,z-13,0,0);
 glBand(&nose,-2,1,2,4,6,4,GL_SHOES,7);
 glBand(&nose,1,4,4,1,4,2,GL_SHOES,7);
}
