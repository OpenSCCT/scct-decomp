// net_role.h -- ENetRole, who decides about a replicated actor
// The complete list of the script packages. Members of this type are bytes.
#ifndef VERSUS_ACTOR_NET_ROLE_H
#define VERSUS_ACTOR_NET_ROLE_H

// Engine.Actor.ENetRole
enum ENetRole {
    ROLE_None,
    ROLE_DumbProxy,
    ROLE_SimulatedProxy,
    ROLE_AutonomousProxy,
    ROLE_Authority,
};

#endif
