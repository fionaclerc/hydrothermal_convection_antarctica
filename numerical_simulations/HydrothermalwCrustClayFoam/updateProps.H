thermo.correct();
rho=thermo.rho();
mu=thermo.mu();
Cp=thermo.Cp();
alphaP=thermo.alphaP();
betaT=thermo.betaT();
// update heat flux
heatFlux = -kr*fvc::grad(T);
advHeatFlux = rho * Cp * U * T;
HFC = -krc*fvc::grad(Tc);
p_rgh = p - rho_rock*gh; 
scalar time = runTime.time().value();

scalar phi_c_sand = 0.45;
scalar phi_0_sand = 0.54;
scalar beta_m_sand = 6.e-8;

scalar phi_c_shale = 0.0;
scalar phi_0_shale = 0.65;
scalar beta_m_shale = 4.e-8;

scalar k0il = 1.54e-19;
scalar mil = 3.58;

scalar nts= .027;
scalar ntil = .0025;

scalar Cs = 100.;
scalar Cil = 51;
scalar Ss = 14.8;

scalar ppp = 0.1;
forAll(mesh.cells(),ii)
{
scalar y = mesh.C()[ii].component(1);
scalar yp = y - z_i.value();
dimensionedScalar p_new = rho_rock*gh[ii];// just the lithostatic pressure.
scalar drho = (rho_rock.value() - rho[ii]) * 9.81;

//scalar phicz_sand = std::exp(-1.0 * y * (1.0 - phi_c_sand) * beta_m_sand * g * drho);
scalar phicz_sand = std::exp(-1.0 * yp * (1.0 - phi_c_sand) * beta_m_sand *drho);
scalar phicz_shale = std::exp(-1.0 * yp * (1.0 - phi_c_shale) * beta_m_shale *drho);

scalar p_term = std::exp(-1.0 * b_sed.value() * p_new.value()/drho);

scalar phi_sand_num = (phi_0_sand - phi_c_sand  + (1 - phi_0_sand) * phi_c_sand * phicz_sand);
scalar phi_sand_den = (phi_0_sand - phi_c_sand  + (1 - phi_0_sand) * phicz_sand);
scalar phi_sand = phi_sand_num / phi_sand_den;

scalar phi_shale_num = (phi_0_shale - phi_c_shale  + (1 - phi_0_shale) * phi_c_shale * phicz_shale);
scalar phi_shale_den = (phi_0_shale - phi_c_shale  + (1 - phi_0_shale) * phicz_shale);
scalar phi_shale = phi_shale_num / phi_shale_den;

scalar phiH = 0.0;

if (clay_fraction.value() > phi_sand)
 phiH = clay_fraction.value() * (phi_shale);
else
 phiH = phi_sand - clay_fraction.value() * (1.0 - phi_shale);


//scalar por_new  = phiH;
scalar por_new = p_term * porosity0.value();
if (time>=t_glaciation.value())
{
//por_new = p_term * porosity1.value();
porosity[ii] = phiH;
} else {
porosity[ii] = por_new;
}
//porosity[ii] = phiH;
scalar keq4il = k0il * std::pow((porosity[ii] - ntil)/(1.0 - porosity[ii] + ntil),mil);
scalar keq1 = std::pow(std::max(porosity[ii] - nts ,0.0),3.0)/std::pow(1.0 - std::max(porosity[ii] - nts,0.0),2.0)/(rho[ii]*rho_rock.value()*Cs*Ss);
scalar perm  = std::min(std::max(std::exp( clay_fraction.value()*std::log(keq4il) + (1.0-clay_fraction.value())*std::log(keq1)),1.e-27), 1.e-8);
scalar por_num = std::pow( porosity[ii] - por_min.value(), nk.value());
scalar por_den = std::pow( 1.0  - porosity[ii] + por_min.value(), nk.value()-1.0);
permeability[ii] = perm;
}

