// Side view: project one eye and cheek from the observed face atlas.
// Keep the front-facing atlas mapping for other camera angles.
static void profileFace(L3Rig *head,int dir){
 BrookCam*c=head->c;
 int x=head->cx,z=head->cz,y=71+head->lift;
 glBand(head,0,6,7,14,15,12,GL_FUR,15);
 glBand(head,6,18,14,14,12,5,GL_FUR,15);
 glBand(head,18,24,14,6,5,1,GL_FUR,15);
 L3Rig cheek=glRig(c,x+dir*6,y+1,z-8,0,0);
 glOval(&cheek,0,10,9,GL_TIP,15);
 L3Rig muzzle=glRig(c,x+dir*13,y+3,z-11,0,0);
 glBand(&muzzle,0,4,4,8,14,9,GL_TIP,15);
 glBand(&muzzle,4,8,8,3,9,2,GL_TIP,15);
 int a=x+dir*4,b=x+dir*13;
 bquad(c,bp(c,a,y+7,z-15,44,36),bp(c,b,y+7,z-14,24,36),
       bp(c,b,y+17,z-12,24,14),bp(c,a,y+17,z-15,44,14),GL_FACE,63,0);
 L3Rig nose=glRig(c,x+dir*19,y+8,z-13,0,0);
 glBand(&nose,-2,1,2,4,6,4,GL_SHOES,7);
 glBand(&nose,1,4,4,1,4,2,GL_SHOES,7);
}
